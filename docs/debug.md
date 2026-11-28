# Debug e saída

O kernel imprime mensagens por `printk()`, que envia para VGA e para a serial COM1.

## API

Arquivos: `kernel/include/debug.h`, `kernel/src/debug.c`, `kernel/src/serial.c`, `kernel/src/terminal.c`

```c
void debug_init(void);
int  printk(const char *format, ...);
void debug_print_string(const char *s);
void debug_dump_code(uintptr_t eip, uint32_t count);
```

- `debug_init()` inicializa a serial (`COM1`, 9600).
- `printk()` formata com `vsnprintf` em buffer de 256 bytes e chama `debug_print_string`.
- `debug_print_string` usa spinlock e imprime no terminal e na serial.
- `debug_dump_code` imprime bytes a partir de um endereço (útil em exceções).

## Exemplos

Log simples:

```c
printk("Inicializando...\r\n");
printk("PID=%u tamanho=%u\r\n", pid, size);
```

Dump de código (usado em exceções):

```c
debug_dump_code((uintptr_t)ctx->eip, 16);
// saída: Bytes em 0x...: AA BB CC ...
```

## Serial

```c
int  serial_init(uint16_t port, int baudrate);
void write_serial(uint16_t port, char a);
```

No QEMU, `make qemu` redireciona serial para `qemu.log`, então dá para acompanhar o boot sem depender da tela.
