# IPC

IPC no Sedge usa **mailboxes por processo**. Cada processo tem um ring buffer de mensagens e uma fila de threads esperando.

## Estruturas

Arquivos: `kernel/include/ipc.h`, `kernel/src/ipc.c`

```c
#define IPC_QUEUE_SIZE 16
#define IPC_MSG_MAX    64

typedef struct ipc_message {
    uint32_t sender_pid;
    uint32_t type;
    uint32_t size;
    uint8_t  data[IPC_MSG_MAX];
} ipc_message_t;

typedef struct mailbox {
    ipc_message_t data[IPC_QUEUE_SIZE];
    ring_buffer_t ring_buffer;
    queue_t       waiters;
} mailbox_t;
```

A mailbox fica dentro de `process_t` e é inicializada em `sched_create_process()`.

## API

```c
int ipc_send(uint32_t pid, uint32_t type, const void *data, uint32_t size);
int ipc_receive(uint32_t *sender_pid, void *buffer, uint32_t size);
```

### `ipc_send`

1. Valida dados e tamanho (`size <= IPC_MSG_MAX`).
2. Procura o processo destino por PID.
3. Copia a mensagem para o ring buffer da mailbox.
4. Se houver thread esperando em `waiters`, acorda uma com `sched_ready`.

Retorna `0` em sucesso.

### `ipc_receive`

1. Valida buffer/tamanho.
2. Se a mailbox estiver vazia, bloqueia a thread atual, coloca em `waiters` e chama `sys_yield()`.
3. Quando há mensagem, faz `ring_buffer_pop`, copia para o buffer e escreve `sender_pid`.

Retorna `0` em sucesso.

## Exemplo prático

Processo A (receptor):

```c
#include <syscall.h>

int main(void) {
    uint32_t sender = 0;
    char msg[IPC_MSG_MAX] = {0};

    if (sys_receive(&sender, msg, sizeof(msg)) == 0) {
        // msg recebeu dados de sender
    }
    return 0;
}
```

Processo B (remetente):

```c
#include <syscall.h>

int main(void) {
    const char text[] = "ping";
    // envia para PID 1, type 100
    int r = sys_send(1, 100, text, sizeof(text));
    return r;
}
```

## Notas rápidas

- Mensagens têm no máximo 64 bytes.
- O tipo (`type`) é definido pela aplicação.
- `sys_send`/`sys_receive` são wrappers de `int 0x80` que chamam `ipc_send`/`ipc_receive` no kernel.
