# Initrd

O initrd é uma imagem simples carregada pelo bootloader e lida pelo kernel em `0xC0050000`. Ele contém arquivos como `/init.sys`.

## Formato

Arquivos: `include/initrd.h`, `lib/src/initrd.c`, gerador `initrd/make-initrd`.

Header (`initrd_header_t`):

```c
uint32_t magic;        // 0x47554D4D ("MMUG")
uint32_t version;      // 1
uint32_t entry_count;
uint32_t data_offset;
```

Entrada (`initrd_entry_t`):

```c
uint32_t type;         // 1=dir, 2=file
uint32_t permissions;
uint32_t name_size;    // inclui '\0'
uint32_t offset;       // offset absoluto na imagem
uint32_t size;
```

Layout:

```text
[header][entries + nomes][dados]
```

## API

```c
void                 initrd_create(initrd_t *out, const void *data);
int                  initrd_check(const initrd_t *initrd);
const initrd_entry_t *initrd_get_entry(const initrd_t *initrd, size_t n);
const initrd_entry_t *initrd_find_entry(const initrd_t *initrd, const char *path);
size_t               initrd_get_len(const initrd_entry_t *entry);
const void *         initrd_get_data(const initrd_t *initrd, const initrd_entry_t *entry);
```

## Como o kernel usa

Em `kmain.c`:

```c
initrd_t initrd;
initrd_create(&initrd, (void *)0xC0050000);
if (initrd_check(&initrd)) goto halt;

const initrd_entry_t *init = initrd_find_entry(&initrd, "/init.sys");
const void *data = initrd_get_data(&initrd, init);
size_t len = initrd_get_len(init);
sys_nprocess(data, len); // cria PID 1
```

## Gerando o initrd

```bash
# compila init e gera imagem (via Makefile do initrd)
make -C initrd
# script: initrd/make-initrd <pasta> <saida>
```

O script percorre a pasta, cria entradas para diretórios/arquivos, grava header/tabela e depois os dados dos arquivos.

## Exemplo: ler uma entrada

```c
initrd_t rd;
initrd_create(&rd, (void *)0xC0050000);

const initrd_entry_t *e = initrd_find_entry(&rd, "/init.sys");
if (e) {
    size_t n = initrd_get_len(e);
    const uint8_t *bytes = initrd_get_data(&rd, e);
    // bytes[0..n-1]
}
```
