# Changelog

Todas as mudanças notáveis do Sedge são documentadas aqui. As entradas seguem as tags do Git em ordem cronológica reversa (da mais nova para a mais velha).

## v0.33.0 - 2026-12-10

- Renomeado os tipos do VFS com o prefixo `vfs_` (`vfs_err_t`, `vfs_handle_t`, `vfs_vol_t`, `vfs_ops_t`, `vfs_fs_t`, `vfs_stat_t`) para consistência e evitando colisão de nomes.
- Ligado VFS aos processos: cada processo agora tem uma tabela de handles (`handle_table_t`) com limite de `MAX_HANDLES_PER_PROCESS`.

## v0.32.0 - 2026-12-07

- Agora o VFS faz uma busca binária o que deixa mais rápido
- Reduzi o número de volumes e filesystems no VFS

## v0.31.1 - 2026-12-05

- Removido sys_nprocess do kmain e funcionalidade de chamar a syscall pelo kernel.

## v0.31.0 - 2026-11-30

- Adicionado copy_to_user e copy_from_user
- Corrigido algumas possíveis vulnerabilidades de segurança no sys_nprocess e IPC

## v0.30.0 - 2026-11-28

- Adicionado vfs_stat e vfs_unmount
- Corrigido pequenos bugs em TODO

## v0.29.0 - 2026-11-27

- Criado a função ring_buffer_size

## v0.28.0 - 2026-11-27

- Criado a função ring_buffer_peek_idx

## v0.27.1 - 2026-11-27

- Removido includes de à stdint e stddef do vfs.c

## v0.27.0 - 2026-11-27

- **VFS**: `stat_t` ganha o campo `type` (`handle_type_t`) e passa a haver `vfs_stat()` e `vfs_unmount()` como pontos de entrada públicos.
- Adicionado o erro `VFS_ERR_OPERATION_NOT_FOUND`; `vfs_check_fs()` agora valida apenas nome e `ops`, e cada operação verifica a callback correspondente antes de delegar.
- `vfs_create()` passa o caminho sem o prefixo do volume, como `vfs_open()`.
- Documentação do VFS e do estado atual atualizada, com justificativa técnica das alterações críticas conforme `RULES.md`.

## v0.26.3 - 2026-11-27 

- Corrigido bug do prefix no vfs_create
- Adicionado nova meta no TODO

## v0.26.2 - 2026-11-25

- em ramfs_open, p = path + 1;
- VFS marcado no TODO

## v0.26.1 - 2026-11-22

- **VFS**: corrigido `vfs_open()`, que não preenchia o nome do volume antes de procurá-lo; o nome agora é copiado com `strncpy()`.
- `handle_t` passa a guardar o `offset`; `stat_t` perde esse campo e ganha `name`/`name_len`.
- `vfs_write()` e a callback `ops.write` recebem `const void *src`.
- `vfs_close()` passa a ser declarada em `vfs.h`.

## v0.26.0 - 2026-11-22

- Adicionado strncpy no string.c e string.h

## v0.25.0 - 2026-11-22

- **VFS reformulado**: `file_t` substituído por `handle_t` (arquivo ou diretório), com `stat_t` para metadados e `ops_t` reunindo as operações de cada filesystem em `fs_t`.
- Novas funções: `vfs_mount()`, `vfs_read()`, `vfs_write()`, `vfs_create()` e `vfs_close()`; `vfs_open()` agora exige o prefixo do volume (`vol:/caminho`).
- `vfs_registry_fs()` rejeita nomes duplicados; adicionados os erros `VFS_ERR_NAME_USED`, `VFS_ERR_NOT_ENOUGH_SPACE`, `VFS_ERR_VOL_NOT_FOUND` e `VFS_ERR_FS_NOT_FOUND`.
- Biblioteca padrão: adicionados `strchr()` e `strcpy()`.
- **RAMFS**: estruturas iniciais e esqueleto de `open`/`close` em `kmain.c` (em andamento).

## v0.24.1 - 2026-11-21

- Adicionadas as macros `SIZE_MAX` e `SSIZE_MAX` em `types.h`.
- `size_t`/`ssize_t` passam a ser definidos por arquitetura (64 bits em x86_64/ARM64, 32 bits em i386/ARM), acompanhando `uintptr_t`/`intptr_t`.

## v0.24.0 - 2026-11-16

- Começando a fazer o VFS
- vfs_open e vfs_registry implementados.
- Helpers: vfs_find_fs e vfs_find_vol
- Reaper movido para sched.c

## v0.23.3 - 2026-11-07

- Reformulação no escalonador(sched.h -> sched.h, thread.h, process.h)
- Resolvido parcialmente vulnerabilidade em nprocess envolvendo memória do kernel(não limitava apenas ao espaço de usuário)
- Criado tipo flags_t para flags de CPU
- Começando a fazer vmm_copy(...)
- Começando a fazer syscalls como sys_map(...) e sys_unmap(...)

## v0.23.2 - 2026-11-05

- Logs limpos

## v0.23.1 - 2026-11-04

- Movido funções genéricas de initrd para a biblioteca padrão do sedge(initrd.c e initrd.h)

## v0.23.0 - 2026-11-04

- **Initrd**: Agora bootloader carrega o initrd em /INITRD, o kernel parsea e lê init.sys dentro dele
- Removido teste de exceção de divisão por zero
- Renomeado lock* pra spinlock*
- Adicionado memcmp, strlen, strcmp e strncmp no string.c e string.h

## v0.22.1 - 2026-11-03

- Alguns arquivos .c e .h formatados

## v0.22.0 - 2026-11-02

- Adicionado itoa em string.c e string.h
- Adicionado vsnprintf no vsnprintf.c e vsnprintf.h
- Adicionado printk no debug.c e debug.h, substitui todos os logs por printk, simplificados
- Adicionado spinlocks em lock.c e lock.h

## v0.21.0 - 2026-11-02

- Processos de usuário podem morrer ao causar exceções
- Adicionado '-O2' nas CFLAGS do kernel
- Seções no link.ld alinhadas agora

## v0.20.2 - 2026-11-02

- Melhorado heap_print() no kernel
- Adicionado va_* em types.h

## v0.20.1 - 2026-11-02

- **Verificação do 386+ corrigida**: Ao verificar que a CPU era 286 ele tentava continuar executando. Agora corrigi colocando jmp halt
- Init removido do carregamento do bootloader

## v0.20.0 - 2026-11-01

- **Bootloader melhor**: Agora bootloader verificar se a CPU é 386+, varios bugs corrigidos e agora usa registradores de 32 bits para cálculos.
- Init removido temporariamente da compilação
- Reescrita de requesitos mínimos para a compilação e para rodar
- Debug de heap adicionado no kernel

## v0.19.1 — 2026-10-31

- **Build**: corrigido o alvo `global_lib` no Makefile principal (de `::` para `:`).
- **Exceções**: includes de `debug.h` e `io.h` padronizados com `<...>`.

## v0.19.0 — 2026-10-31

- **IPC**: mailbox por processo com ring buffer e fila de espera; `ipc_send()`/`ipc_receive()` e syscalls `SYS_SEND`/`SYS_RECEIVE`.
- Header interno movido para `kernel/include/ipc.h`; mensagens com remetente, tipo, tamanho e até 64 bytes.
- O receptor bloqueia na fila de espera do mailbox e é acordado quando chega uma mensagem.

## v0.18.1 — 2026-10-31

- **Syscalls**: implementação movida para `kernel/src/arch/i686/syscall.c`, com `SYS_GETPPID`, `SYS_NTHREAD`, `SYS_NPROCESS` e `SYS_SLEEP`.
- Novo header de usuário em `include/arch/i686/syscall.h` (declarações `static inline`) e macro `KERNEL` nos Makefiles.
- **Processos**: campo `dad` e `sched_get_current_ppid()`; novos processos herdam o processo atual como pai.
- **`kmain`**: `sys_nprocess()` substitui o `spawn()` interno; `init` cria um novo processo de demonstração com `sys_nprocess`.
- **VMM**: `vmm_map()` também atualiza as flags da PDE, permitindo mapear páginas de usuário corretamente.
- **Build**: `init` e kernel passam a incluir `include/arch/$(ARCH)`; `init.sys` compila com o novo header.

## v0.18.0 — 2026-10-31

- **Fila**: `queue_push()` agora remove o nó de qualquer fila anterior antes de inseri-lo; adicionada `queue_get()` para acesso por índice.
- **Escalonador**: estados de thread (`THREAD_RUNNING`, `THREAD_READY`, `THREAD_BLOCKED`, `THREAD_ZOMBIE`, `THREAD_SLEEPING`, `THREAD_FREE`) substituem `sched_thread_state()`.
- Fila de threads dormindo (`sleep_queue`) e `sched_thread_sleep()`; o timer acorda as threads quando `wake_tick` é alcançado.
- Adicionados `sched_get_current_thread()` e `sched_get_ms_per_tick()`.
- Threads do processo idle agora usam contexto de kernel; `sched_destroy_thread()` marca a thread como `THREAD_FREE`.
- `schedule()` só devolve a thread atual à fila de prontos quando ela está em execução e não sobrescreve o contexto quando `ctx` é nulo.

## v0.17.1 — 2026-10-27 (provisório)

- **IPC/processos/threads**: estruturas iniciais para IPC, processos e threads; mudanças no escalonador para suportar processo/thread em andamento e organização de código.
- **Init**: ajuste temporário em `init/src/main.c`.
- **Build**: atualizações nos Makefiles relacionados.

## v0.17.0 — 2026-10-27

- **Syscalls**: `int 0x80` com `SYS_EXIT` (0) e `SYS_GETPID` (1); adicionados `syscall_handler()`/`syscall_init()` no kernel e vetor `0x80` exposto ao usuário (DPL 3).
- **Espaço de usuário**: novo programa `init/` linkado em `0x400000`, com `_start` que chama `main` e encerra pela syscall de exit.
- Novo header `include/syscall.h` com `sys_exit()` e `sys_getpid()`.
- **`kmain`**: `spawn()` cria processo e thread, copia o programa para o CR3 do processo em `0x400000` e o coloca na fila de prontos; o `init` é lançado após a inicialização das syscalls.
- **Bootloader**: carrega `INIT.SYS` em `0x5000` junto do kernel.
- **Build**: novo alvo `init`, compilação do programa de usuário e cópia de `init.sys` para a imagem FAT.

## v0.16.3 — 2026-10-27

- **IDT**: adicionado `idt_set_dpl()` para alterar o DPL de uma entrada (preparação para interrupções de usuário).
- Corrigida a verificação de limite em `idt_set_handler()` (`>` para `>=`).
- Formatação de `idt.c` e `idt.h`.

## v0.16.2 — 2026-10-27

- **Escalonador**: adicionadas `sched_blocked()` e `sched_zombie()`; `sched_ready()` agora remove a thread de qualquer fila antes de enfileirá-la.
- `sched_destroy_thread()` reorganizada: libera as pilhas, remove a thread da fila e zera a estrutura.
- Separação entre `timer_handler()` (ticks e EOI) e `schedule()` (escolha da próxima thread); as filas `ready`, `blocked` e `zombie` deixaram de ser estáticas.
- Adicionados `sched_get_current_pid()` e `sched_exit_current_thread()`; a thread agora guarda `exit_code`.
- Ao escalonar, a thread atual só volta para a fila de prontos se estiver no estado *running*.

## v0.16.1 — 2026-10-27

- **I/O**: `read_eflags`/`write_eflags` renomeadas para `read_flags`/`write_flags` e passam a usar `uintptr_t`.
- **Debug**: adicionado `debug_dump_code()`; o tratador de exceções agora despeja os 16 bytes de código em `eip`.
- **PMM/VMM**: removidas as mensagens de log de alocação, mapeamento e desmapeamento de páginas.
- Formatação de `io.h`, `vmm.c`, `pmm.c`, `debug.c` e `exception.c`.

## v0.16.0 — 2026-10-27

- **Estilo**: reformatação dos módulos de base para o estilo K&R (chaves na mesma linha), indentação com tabs e quebra de linhas longas.
- Ordenação alfabética dos `#include` em kernel, `lib/` e headers.
- Sem mudanças de comportamento.

## v0.15.3 — 2026-10-25

- **README**: adicionado aviso sobre tradução assistida por IA e indicação de mudança para português a partir de 22/10/2026.

## v0.15.2 — 2026-10-25

- **IDT/Tratamento de interrupções**: novos tratadores e ajustes em `idt.asm`/`idt.h`; adicionado suporte a chamadas de sistema via interrupção (estrutura para `syscall`).
- **I/O**: adicionado `io.h` com funções para ler/escrever portas (in/out) em assembly.
- **VMM**: adicionado mapeamento de heap do kernel, melhorias em mapeamento/unmapeamento e tratamento de page fault mais completo.
- **Heap**: pequenos ajustes.
- **Escalonador**: reescrita significativa do escalonador com tarefas/threads, filas, troca de contexto aprimorada e suporte a syscall; `kmain` atualizado para inicializar multitarefa.

## v0.15.1 — 2026-10-25

- **Fila**: nó da fila agora armazena ponteiro para a fila (`queue_node_t.q`); `queue_remove()` passa a receber apenas o nó e atualiza o contador da fila.

## v0.15.0 — 2026-10-22

- **Troca de contexto consolidada**: o escalonador salva o contexto atual diretamente em `current_thread->sp`, muda para o espaço de endereçamento do processo alvo (`write_cr3`) e atualiza `esp0`/`ss0` da TSS a cada troca (exceto para a thread idle).
- `thread` agora rastreia tanto a base da pilha quanto o ponteiro de pilha (`stack`/`sp` e `stack0`/`sp0`).
- TSS: `tss_flush()` agora recebe o seletor como argumento em vez de fixar `0x28`; adicionado `tss_set_sp0()`.
- Fila: contador interno `size` e novo `queue_size()`.
- API do escalonador: `sched_create_process()` não recebe mais `is_kernel`; `sched_create_thread()` declarada; o processo idle não aloca mais uma pilha de kernel separada.
- Build: `mkfs.fat` não usa mais `--mbr=y`, deixando o setor de boot para o bootloader do próprio projeto.
- README: seção sobre suporte a editores e o `compile_commands.json` mantido manualmente.

## v0.14.1 — 2026-10-12

Alterados alguns nomes em sched.*.

## v0.14.0 — 2026-10-03

- **Multitarefa inicial!**
  - TSS (Task State Segment) configurado na GDT com suporte a troca de pilha.
  - Fila (`queue.h`/`queue.c` em `lib/`) para estados de tarefa.
  - Escalonador reescrito com filas de prontos; tarefas com contexto próprio.

## v0.13.1 — 2026-10-02

- Mais logs em `heap.c`.

## v0.13.0 — 2026-10-01

- Build com mensagens de compilação detalhadas; novo diretório `lib/` com `string.c` junto ao kernel.

## v0.12.1 — 2026-09-30

- Escalonador simplificado/removido temporariamente ("retornando à simplicidade").

## v0.12.0 — 2026-09-26

- **Escalonador experimental**: estruturas de tarefas e base da troca de contexto iniciadas, ganchos na IDT/timer.

## v0.11.2 — 2026-09-26

- Mais logs no PMM e no VMM.

## v0.11.1 — 2026-09-25

- Adicionados logs em todos os subsistemas (e820, exceções, GDT/IDT, PMM, VMM, heap, PIC, PIT).

## v0.11.0 — 2026-09-25

- **Serial (COM)**: funções básicas de escrita serial e módulo `debug.c`; `kmain` e terminal ajustados para usar a serial como saída de depuração.

## v0.10.1 — 2026-09-25

- Corrigidas as declarações (protótipos) em `pmm.h`/`vmm.h`.

## v0.10.0 — 2026-09-24

- Heap: divisão e fusão (coalescência) de blocos na liberação. *(marcado depois, mas historicamente pertence aqui)*

## v0.9.2 — 2026-09-25

- Corrigida a rolagem do terminal de texto.

## v0.9.1 — 2026-09-24

- Removida a mensagem de inicialização do PMM; `kmain` simplificado.

## v0.9.0 — 2026-09-22

- **Heap do kernel** (`heap.c`) com alocador próprio.
- Revisão importante do PMM/VMM: limpeza do e820, tipos revisados, `vmm.h`/`pmm.h` ajustados.
- Suporte a depuração com GDB (Makefile + README).

## v0.8.1 — 2026-09-18

- Base do escalonador: `timer.c` transformado em `sched.c` com contadores/base de escalonamento.

## v0.8.0 — 2026-09-14

- VMM: adicionado `vmm_clone()` (clonagem de espaço de endereçamento).

## v0.7.0 — 2026-09-01

- VMM: adicionados `vmm_alloc_pages` e `vmm_free_pages` (alocação contígua de páginas virtuais).

## v0.6.3 — 2026-08-30

- Removidas as mensagens de depuração do PMM/VMM.

## v0.6.2 — 2026-08-29

- Corrigido page fault ao desmapear o primeiro MiB; VMM reorganizado (mais auxiliares, menos mensagens).

## v0.6.1 — 2026-08-29

- Correção do timer: enviar EOI ao PIC a cada tick.

## v0.6.0 — 2026-08-29

- **Timer (PIT)**: driver do PIT e contador de ticks; tratador de page fault registrado (inicialmente apenas registrado em log).

## v0.5.8 — 2026-08-29

- Renomeação de tipos para consistência (`u8`/`u16`/`u32`…) em todo o kernel.

## v0.5.7 — 2026-08-29

- VMM tornado mais genérico (assinaturas e flags unificadas).

## v0.5.6 — 2026-08-29

- VMM: desmapeado o primeiro MiB de memória (área de memória baixa liberada).

## v0.5.5 — 2026-08-29

- Correção da formatação (`\r`) nas mensagens de `exception_handler`.

## v0.5.4 — 2026-08-29

- **Reescrita do tratamento de interrupções**: novo modelo de IDT com `exception.c`, tratadores centralizados e correções de I/O (retorno de carro nas mensagens de erro).
- `SOURCE` renomeado para `SRC` nos Makefiles.

## v0.5.3 — 2026-08-26

- VMM mais completo: `vmm_map`/`vmm_unmap`, mapeamento de páginas com flags.

## v0.5.2 — 2026-08-26

- Melhorias no PMM (inicialização de bitmap mais robusta) e avanços no VMM.

## v0.5.1 — 2026-08-26

- Adicionado `bitmap_find_free_bit`; o PMM agora usa busca por bit livre para a alocação de páginas.
- Base do VMM: estruturas iniciais e diretório de páginas (`vmm.c`), iniciando o suporte a kernel em higher-half.

## v0.4.0 — 2026-08-22

- **PMM (Gerenciador de Memória Física)**: alocação de páginas físicas baseada em um bitmap construído a partir do mapa E820.
- `types.h`: adicionadas as macros `ALIGN_UP`/`ALIGN_DOWN`.
- README: guia de compilação do compilador cruzado.

## v0.3.0 — 2026-08-21

- Kernel: análise do mapa de memória E820 coletado pelo bootloader e impressão da memória total.
- Kernel: PIC remapeado para os vetores corretos (0x20+).
- Build: kernel compilado com o compilador cruzado GCC i686-elf; nomes de imagem versionados (macros `NAME`/`VERSION`); `source/` renomeado para `src/`.

## v0.2.0 — 2026-08-04

- Kernel: entrada em assembly organizada (flag de direção limpa, BSS zerada), correção da nomenclatura da GDT e sintaxe em minúsculas.
- Kernel: IDT adicionada com tratadores básicos de exceções.

## v0.1.0 — 2026-07-27

Primeira versão. Base funcional do sistema:

- **Bootloader em dois estágios** (stage1/stage2) em assembly: setor de boot com leituras de disco via INT 13h, e stage2 com driver de disco, console próprio e um driver FAT completo (leitura da tabela FAT, diretórios, `fat_read_file`).
- **Carregamento do kernel**: o stage2 detecta o tipo de FAT, carrega a imagem do kernel e salta para ela.
- **Kernel i686 inicial**: GDT recarregada, BSS zerada, driver de terminal em modo texto VGA.
- **Sistema de build com GNU Make**: imagem FAT16 gerada automaticamente, alvo QEMU e modo silencioso.

  ---

Nota: `v0.9.2` foi marcado fora de ordem (depois de `v0.11.0`), mas no histórico do Git ele fica entre `v0.9.1` e `v0.10.0` — este changelog segue a ordem do histórico.
