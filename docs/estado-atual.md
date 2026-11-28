# Estado atual e pendências

> Este documento consolida o que **funciona**, o que está **incompleto** e os **problemas conhecidos** do código atual. A lista de pendências é [`TODO.md`](../TODO.md); o histórico de versões é [`CHANGELOG.md`](../CHANGELOG.md).

## Matriz de status

| Subsistema | Status | Observação |
|---|---|---|
| Bootloader 2 estágios + FAT12 | ✅ funcional | carrega kernel e initrd; sem subdiretórios |
| E820 + PMM | ✅ funcional | bitmap de páginas físicas |
| VMM | ✅ funcional | higher-half, recursivo, clone de CR3; sem COW/demand paging |
| Heap | ✅ funcional | first-fit, split e coalescência no free |
| GDT/IDT/TSS/exceções | ✅ funcional | user DPL 3, dump de 16 bytes em EIP |
| PIC/PIT/timer | ⚠️ parcial | só IRQ0; sem teclado |
| Escalonador | ⚠️ parcial | round-robin; limpeza de zombies e processos incompleta |
| Syscalls | ⚠️ parcial | nem todas as syscalls são despachadas; sem validação de usuário |
| IPC | ⚠️ parcial | mailbox funcional; sem travamento e sem filtro de tipo |
| Initrd + `init` | ✅ funcional | `/init.sys` → PID 1, `SYS_EXIT(42)` |
| VFS | 🚧 em construção | camada de despacho com validação de callbacks e API de `stat`/`unmount`; nenhum FS montado |
| RAMFS | 🚧 esqueleto | em `kmain.c`, nunca inicializado |
| Saída VGA/serial | ✅ funcional | mensagens duplicadas, cor fixa |

## Pendências explícitas

A referência é [`TODO.md`](../TODO.md): validação de ponteiros de usuário, ajustes no VFS (`vfs_check_fs`, `vfs_create`, `vfs_open`, `vfs_unmount`) e `ring_buffer_peek_idx` na biblioteca.

[`IDEAS.md`](../IDEAS.md) registra uma ideia para **spawn de processos**: uma thread do kernel criaria processos em uma lista. Hoje o spawn é feito por `sys_nprocess()` a partir do `kmain` (e, futuramente, por qualquer processo de usuário).

## Problemas conhecidos por subsistema

### Bootloader e build

| Problema | local |
|---|---|
| Stage1 lê exatamente 62 setores; crescimento do stage2 corrompe a FAT | `bootloader/stage1/src/main.asm` |
| `fat_find_in_root_dir()` retorna `CF=0` em erro (`stc` seguido de `clc`) | `bootloader/stage2/src/fat.asm` |
| `fat_read_file()` lê clusters completos e ignora `file_size` no último | idem |
| Bug de borda em FAT16 quando a entrada cruza o fim do setor | idem |
| A20 apenas pela porta `0x92`, sem fallback | `32bit.asm` |
| `INCLUDES` quebrado nos Makefiles de stage1/stage2 | `bootloader/*/Makefile` |
| `$(INIT)` indefinido no Makefile raiz; `DEPDIR` não usado | `Makefile` |
| `compile_commands.json` não é gerado por alvo Make; precisa ser mantido manualmente | `README.md`, `.gitignore` |

### Memória

| Problema | local |
|---|---|
| `pmm_alloc_page()` usa `0` como falha; `pmm_free_page()` não valida argumento | `pmm.c` |
| `bitmap_find_free_bit()` ambíguo (0 = livre ou "nenhum"); sem checagem de limites | `bitmap.h` |
| `vmm_clone()` não copia páginas de usuário; sem COW | `vmm.c` |
| `vmm_destroy()` não libera a página do diretório (feita pelo chamador) | `vmm.c`, `process.c` |
| Heap sem `magic`: double-free e ponteiro interior não detectados | `heap.c` |
| `heap_expand()` não divide o bloco novo (fragmentação interna) | `heap.c` |
| Alinhamento do heap de apenas 4 bytes em i386 | `heap.c` |

### Interrupções, escalonador e syscalls

| Problema | local |
|---|---|
| IRQ1 (teclado) mascarada e sem handler; demais IRQs sem uso | `pic.c`, `sched.c` |
| `pit_set_frequency()` desmascara IRQ0 duas vezes; divisor truncado | `pit.c` |
| `ms_per_tick == 0` para frequências > 1000 Hz | `sched.c` |
| `zombie_queue` nunca é drenada; `exit_code` nunca lido | `thread.c`, `sched.c` |
| Processos com threads que só chamam `SYS_EXIT` não viram `PROCESS_DYING` → vazamento de CR3 | `thread.c`, `sched.c` |
| Slots com falha na criação ficam `THREAD_RUNNING` em vez de `THREAD_FREE` | `thread.c` |
| `schedule()` pode deixar a thread atual fora das filas; sem fallback idle | `sched.c` |
| `tss.esp0` aponta para o topo da pilha: interrupções aninhadas sobrescrevem o frame | `sched.c` |
| `write_cr3()` incondicional em cada troca | `sched.c` |
| `queue_remove(NULL)` desreferencia antes do teste | `lib/src/queue.c` |
| `sys_map`/`sys_unmap` não despachados (`default: ret = -1`) | `syscall.c` |
| Sem validação de ponteiros de usuário | `syscall.c`, `TODO.md` |

### IPC, VFS e RAMFS

| Problema | local |
|---|---|
| Ring buffer e fila `waiters` sem spinlock/`cli` | `ipc.c` |
| Race após o wake: mensagem pode ter sido consumida por outra thread | `ipc.c` |
| `ipc_receive()` descarta `type` e trunca silenciosamente mensagens grandes | `ipc.c` |
| Apenas um waiter acordado por mensagem | `ipc.c` |
| `vfs_create()` valida `ops->write` em vez de `ops->create` | `vfs.c` |
| `vfs_unmount()` não trunca o nome no `':'` e não libera o slot do volume | `vfs.c` |
| `vfs_open()` não verifica `h` antes de `h->vol = vol` | `vfs.c` |
| Sem syscalls de VFS; `vfs_stat()`/`vfs_unmount()` só são chamáveis pelo kernel | `vfs.h`, `vfs.c` |
| Nenhum FS registrado/montado; RAMFS inalcançável e incompleto | `kmain.c` |
| `ramfs_init()` não atribui `fs->ops = ops`; `ramfs_open()` não retorna | `kmain.c` |

### Initrd e biblioteca

| Problema | local |
|---|---|
| `initrd_check()` valida só ponteiros e magic; offsets/tamanhos não conferidos | `lib/src/initrd.c` |
| `initrd_find_entry()` O(n²) e exige `name_size` exato | `lib/src/initrd.c` |
| `.bss` do `init` não é zerada no startup | `initrd/init/src/arch/i686/entry.asm` |
| `strncpy()` não garante NUL quando `strlen(src) >= n` | `lib/src/string.c` |
| `vsnprintf()` ignora precisão e várias flags; `printk` trunca em 255 bytes | `vsnprintf.c`, `debug.c` |
| `debug_log_string()` declarada, nunca implementada | `debug.h` |
| Terminal/VGA sem checagem de limites e cor fixa `0x07` | `vga.c`, `terminal.c` |

## Convenções para contribuição

- Código e documentação em **português**; nomes de funções e variáveis permanecem em inglês.
- Estilo K&R (chaves na mesma linha), indentação com tabs e includes ordenados alfabeticamente.
- Ao adicionar um arquivo-fonte a uma lista `SRC`, atualizar também o `compile_commands.json` manual ([build.md](build.md#suporte-a-editores)).
- Ao alterar o comportamento do kernel, atualizar o `CHANGELOG.md` e esta documentação.
- Alterações em componentes críticos devem registrar a justificativa técnica exigida por [`RULES.md`](../RULES.md); exemplo em [vfs.md](vfs.md#justificativa-das-alterações-no-vfs).

## Ver também

- [Visão geral](visao-geral.md)
- [Documentação individual de cada subsistema](README.md)
- [`TODO.md`](../TODO.md) · [`IDEAS.md`](../IDEAS.md) · [`CHANGELOG.md`](../CHANGELOG.md)
