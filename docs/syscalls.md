# Syscalls

Syscalls usam `int $0x80`. O número vai em `EAX` e o retorno volta em `EAX`.

## Convenção

Arquivo: `include/arch/i686/syscall.h` (wrappers de usuário) e `kernel/src/arch/i686/syscall.c` (dispatch no kernel).

| Reg | Uso |
|---|---|
| `EAX` | número da syscall / retorno |
| `EBX` | arg1 |
| `ECX` | arg2 |
| `EDX` | arg3 / tamanho ou flags |
| `ESI` | ponteiro arg |
| `EDI` | ponteiro arg |

## Tabela

| Nº | Nome | Assinatura | Retorno |
|---:|---|---|---|
| 0 | `SYS_EXIT` | `sys_exit(int status)` | não retorna |
| 1 | `SYS_GETPID` | `sys_getpid(void)` | PID |
| 2 | `SYS_GETPPID` | `sys_getppid(void)` | PPID |
| 3 | `SYS_NPROCESS` | `sys_nprocess(const void *entry, uint32_t n)` | PID ou 0 |
| 4 | `SYS_NTHREAD` | `sys_nthread(void (*entry)(void))` | 0 ou -1 |
| 5 | `SYS_SLEEP` | `sys_sleep(uint32_t ms)` | - |
| 6 | `SYS_SEND` | `sys_send(uint32_t pid, uint32_t type, const void *data, size_t size)` | 0 ou erro |
| 7 | `SYS_RECEIVE` | `sys_receive(uint32_t *sender_pid, void *buffer, size_t size)` | 0 ou erro |
| 8 | `SYS_MAP` | `sys_map(uintptr_t phys, uintptr_t virt, uint32_t pages, uint32_t flags)` | stub |
| 9 | `SYS_UNMAP` | `sys_unmap(uintptr_t virt, uint32_t pages)` | stub |

`int $0x81` chama `sys_yield()` e cede a CPU ao escalonador.

## Como usar no userland

Inclua o header:

```c
#include <syscall.h>

int main(void) {
    uint32_t pid = sys_getpid();
    (void)pid;
    return 42; // entry.asm converte retorno de main em SYS_EXIT
}
```

Criar thread:

```c
void worker(void) {
    sys_sleep(10);
    sys_exit(0);
}

int main(void) {
    if (sys_nthread(worker) == 0) {
        sys_yield();
    }
    return 0;
}
```

Enviar/receber IPC:

```c
uint32_t sender = 0;
char buf[64];

int r = sys_receive(&sender, buf, sizeof(buf));
if (r == 0) {
    // mensagem recebida em buf, de sender
}

const char msg[] = "oi";
sys_send(2, 1, msg, sizeof(msg));
```

## `SYS_NPROCESS`

Usada pelo kernel para carregar o `init`: copia `n` bytes da imagem para um novo processo, mapeia em `0x400000` (user, RW), cria thread inicial e retorna o PID.
