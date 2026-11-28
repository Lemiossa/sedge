# Memória

O kernel usa três camadas: **PMM** (páginas físicas), **VMM** (paginação/endereços virtuais) e **heap** (alocação dinâmica).

## PMM — páginas físicas

Arquivo: `kernel/src/arch/i686/pmm.c`, `kernel/include/arch/i686/pmm.h`

- Página: `PAGE_SIZE = 4096` bytes.
- O PMM lê o mapa E820 e mantém um bitmap: 1 bit por página física (1 = usada, 0 = livre).
- O bitmap fica logo após o fim do kernel (`__kernel_end`).
- Na inicialização, marca tudo como usado, libera regiões E820 tipo 1, depois reserva kernel/bitmap e as primeiras 16 páginas.

API:

```c
void     pmm_init(void);
uintptr_t pmm_alloc_page(void);   // retorna endereço físico, ou 0
void     pmm_free_page(uintptr_t page);
```

Exemplo:

```c
uintptr_t phys = pmm_alloc_page();
if (phys) {
    // usar a página física...
    pmm_free_page(phys);
}
```

## VMM — memória virtual

Arquivo: `kernel/src/arch/i686/vmm.c`, `kernel/include/arch/i686/vmm.h`

- Paginação x86 de 2 níveis (PDE/PTE), páginas de 4 KiB.
- Diretório recursivo: `0xFFFFF000` (PDEs) e `0xFFC00000` (PTs).
- `kernel_cr3` guarda o CR3 do kernel.
- `vmm_init()` salva o CR3 atual e remove a identidade do primeiro MiB.

Flags comuns:

```c
VMM_FLAGS_PRESENT  // página presente
VMM_FLAGS_RW       // escrita permitida
VMM_FLAGS_USER     // acessível em ring 3
```

API principal:

```c
int   vmm_map(uintptr_t virt, uintptr_t phys, uint32_t flags);
int   vmm_unmap(uintptr_t virt);
void *vmm_alloc_pages(uint32_t n, uint32_t flags);
void *vmm_alloc_pages_region(uint32_t n, uint32_t flags, uintptr_t start, uintptr_t end);
int   vmm_free_pages(uint32_t n, void *virt);
uintptr_t vmm_clone(void);      // clona CR3 (copia kernel PDE 768..1023)
void  vmm_destroy(uintptr_t cr3);
```

Variantes `*_in(cr3, ...)` fazem a mesma operação em outro address space.

Exemplo — mapear uma página:

```c
uintptr_t phys = pmm_alloc_page();
uintptr_t virt = 0xD0000000;
if (phys && vmm_map(virt, phys, VMM_FLAGS_PRESENT | VMM_FLAGS_RW) == 0) {
    // virt -> phys mapeado
}
```

Exemplo — alocar páginas virtuais já mapeadas:

```c
void *buf = vmm_alloc_pages(4, VMM_FLAGS_PRESENT | VMM_FLAGS_RW);
if (buf) {
    // 4 páginas (16 KiB)
    vmm_free_pages(4, buf);
}
```

## Heap do kernel

Arquivo: `kernel/src/heap.c`, `kernel/include/heap.h`

- Região: começa em `HEAP_VIRTUAL_ADDRESS = 0xE0000000`.
- Inicial: `HEAP_INITIAL_PAGES = 24` páginas.
- Alocador first-fit com blocos duplamente ligados.
- `heap_alloc` alinha tamanho, divide bloco quando sobra espaço (`HEAP_SPLIT_BLOCK_MIN_SIZE = 32`), e expande o heap se necessário.
- `heap_free` marca livre e mescla blocos vizinhos livres.

API:

```c
void  heap_init(void);
void *heap_alloc(size_t size);
void  heap_free(void *ptr);
void  heap_print(void);   // debug
```

Exemplo:

```c
char *msg = heap_alloc(64);
if (msg) {
    // usar msg...
    heap_free(msg);
}
```
