# Escalonador, processos e threads

O escalonador é round-robin por tick do PIT. Cada processo tem seu próprio `cr3` e até 8 threads.

## Estruturas

Arquivos: `kernel/include/sched/*.h`, `kernel/src/sched/*.c`

### Processo (`process_t`)

```c
#define THREAD_PER_PROCESS 8
#define CAP_PER_PROCESS   16

typedef struct process {
    mailbox_t mailbox;
    thread_t threads[THREAD_PER_PROCESS];
    cap_t caps[CAP_PER_PROCESS];
    uint32_t num_threads;
    struct process *prev, *next, *parent;
    uintptr_t cr3;
    process_state_t state;   // PROCESS_NORMAL | PROCESS_DYING
    pid_t pid;
} process_t;
```

### Thread (`thread_t`)

```c
typedef struct thread {
    queue_node_t node;
    uintptr_t stack, sp;     // pilha de usuário
    uintptr_t stack0, sp0;   // pilha de kernel / frame salvo
    thread_state_t state;    // RUNNING, READY, BLOCKED, ZOMBIE, SLEEPING, FREE
    int32_t exit_code;
    uint32_t wake_tick;
    pid_t pid;
} thread_t;
```

## Inicialização

`sched_init(frequency)`:

1. Configura PIT e registra `timer_handler` na IRQ0 (vetor 32).
2. Cria o processo idle (PID 0), usando `kernel_cr3`.
3. Inicializa filas: `ready_queue`, `zombie_queue`, `sleep_queue`.
4. Registra `schedule` no vetor `0x81` (DPL 3) para `sys_yield`.
5. Cria a thread `reaper_thread`.

## Como a troca de contexto funciona

- A cada tick, `timer_handler` incrementa `ticks`, envia EOI, acorda threads em sleep e chama `schedule(ctx)`.
- `schedule` salva o frame atual em `current_thread->sp0`, coloca a thread em `ready_queue` se ela estava `RUNNING`, pega a próxima thread pronta e chama `switch_context`.
- `switch_context` atualiza `current_thread`, ajusta `TSS.esp0`, troca `CR3` e faz `restore_context(sp0)` (iret).

## Pilhas de usuário

Cada thread de usuário recebe uma pilha de 64 KiB, com guard page entre slots:

```c
#define USER_STACK_PAGES 16
#define USER_STACK_TOP   0xBFFFF000
// sp    = USER_STACK_TOP - idx * (USER_STACK_SIZE + PAGE_SIZE)
// stack = sp - USER_STACK_SIZE
```

## API comum

```c
int        sched_init(uint16_t frequency);
uint32_t   sched_get_ticks(void);
uint32_t   sched_get_ms_per_tick(void);

process_t *sched_create_process(void);
void       sched_destroy_process(process_t *proc);
process_t *sched_get_process(pid_t pid);

thread_t  *sched_create_thread(uintptr_t loc, pid_t pid);
void       sched_ready(thread_t *thread);
void       sched_sleep(thread_t *thread);
```

## Exemplo prático: criar processo e thread

Criar processo com imagem em ring 3 (como o kernel faz com o init):

```c
pid_t pid = sys_nprocess(image_ptr, image_size); // cria processo + thread em 0x400000
```

Criar uma thread extra no processo atual (do userland):

```c
void worker(void) {
    // trabalho...
    sys_exit(0);
}

int r = sys_nthread(worker);
if (r == 0) {
    // thread pronta para rodar
}
```

Dormir por 100 ms:

```c
sys_sleep(100);
```

## Reaper

A thread `reaper_thread` roda no PID 0, acorda a cada 5s e destrói processos com estado `PROCESS_DYING`.
