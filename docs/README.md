# Documentação

Referência rápida do Sedge (OS hobby x86/i686).

## Visão geral

- Kernel em higher-half (`0xC0010000`), boot próprio (sem Multiboot), imagem FAT12 1.44 MiB.
- Código/docs em português; nomes de funções/variáveis em inglês.
- Detalhes de versão: `CHANGELOG.md`. Pendências: `TODO.md`.

## Build e execução

Requisitos: NASM, dosfstools, mtools, GCC cruzado `i686-elf` + binutils, Python 3. Opcional: QEMU, GDB.

```bash
make          # gera build/images/Sedge_i686-<versão>[_debug].img
make qemu     # roda no QEMU (serial em qemu.log)
make qemu-ng  # QEMU sem GUI
make clean
```

`DEBUG=1` é o padrão. `VERSION` vem do `Makefile` raiz.

## Boot e memória

Fluxo: BIOS -> stage1 -> stage2 (FAT12, E820, A20, GDT, paginação) -> `kmain()` -> carrega `/init.sys` do initrd -> PID 1 em ring 3.

| Endereço | Uso |
|---|---|
| `0x0000:0x7C00` | bootloader/stage1 |
| `0x7E00` | stage2 |
| `0x10000` / `0xC0010000` | kernel (fís/vrt) |
| `0x50000` / `0xC0050000` | initrd |
| `0x500` / `0xC0000500` | mapa E820 |
| `0xC00B8000` | VGA texto |
| `0x400000` | imagem de usuário (`init`) |
| `0xBFF78000`..`0xBFFFF000` | pilhas de usuário (8 slots, 64 KiB + guard) |
| `0xE0000000` | heap do kernel |
| `0xFFC00000` | page tables recursivas |

## Syscalls (`int 0x80`)

`EAX` = nº/retorno. Convenção em `include/arch/i686/syscall.h`.

| Nº | Nome | Args principais |
|---:|---|---|
| 0 | `SYS_EXIT` | `ebx=status` |
| 1 | `SYS_GETPID` | - |
| 2 | `SYS_GETPPID` | - |
| 3 | `SYS_NPROCESS` | `ebx=entry, ecx=n` |
| 4 | `SYS_NTHREAD` | `ebx=entry` |
| 5 | `SYS_SLEEP` | `ebx=ms` |
| 6 | `SYS_SEND` | `ebx=pid, ecx=type, esi=data, edx=size` |
| 7 | `SYS_RECEIVE` | `esi=sender_pid, edi=buffer, ebx=size` |
| 8 | `SYS_MAP` | stub/não despachado |
| 9 | `SYS_UNMAP` | stub/não despachado |

`int 0x81`: yield (`sys_yield`).

## Documentação por área

- [Memória (PMM/VMM/Heap)](memoria.md)
- [Escalonador, processos e threads](escalonador.md)
- [Syscalls](syscalls.md)
- [IPC](ipc.md)
- [VFS](vfs.md)
- [Initrd](initrd.md)
- [Debug e saída](debug.md)

## Estrutura do código

| Caminho | Conteúdo |
|---|---|
| `bootloader/` | stage1/stage2 (NASM), FAT12, E820, entrada em 32 bits |
| `kernel/src/kmain.c` | inicialização do kernel |
| `kernel/src/arch/i686/` | GDT/IDT/TSS, exceções, PMM/VMM, syscalls, entry/linker |
| `kernel/src/sched/` | processos, threads, escalonador round-robin |
| `kernel/src/` | heap, PIC/PIT, IPC, VFS, terminal/VGA/serial/debug |
| `lib/src/` | string, bitmap, queue, ring_buffer, vsnprintf, initrd |
| `include/`, `kernel/include/` | headers públicos/internos |
| `initrd/` | gerador da imagem e programa `init` |

## Estado

Base funcional: boot, PMM/VMM/heap, interrupções, escalonador round-robin, syscalls principais, IPC por mailbox, initrd/init. Para pendências, veja `TODO.md`.
