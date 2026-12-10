# VFS

O VFS é a camada que resolve caminhos no formato `volume:/caminho` e delega operações para o filesystem registrado e montado. Não há cache, dentry, permissões nem syscalls de arquivo: as operações são chamadas diretamente pelo kernel.

Arquivos: `kernel/include/vfs.h`, `kernel/src/vfs.c`. Há um esqueleto de RAMFS em `kernel/src/kmain.c`, ainda sem registro nem montagem no boot.

## Constantes e erros

```c
#define VFS_FILESYSTEM_NAME_LEN 8
#define VFS_VOLUME_NAME_LEN     8
#define VFS_VOLUMES             64
#define VFS_FILESYSTEMS         16
```

Nomes de volume e filesystem são limitados a 7 caracteres + NUL (`name[0] == 0` indica entrada livre). O estado global em `vfs.c` é `filesystems[]`, `volumes[]`, `num_filesystems` e `num_volumes`.

| Constante | Valor | Significado |
|---|---:|---|
| `VFS_ERR_OK` | 0 | sucesso |
| `VFS_ERR_INVALID` | 1 | argumento inválido |
| `VFS_ERR_NOT_FOUND` | 2 | não encontrado |
| `VFS_ERR_BUSY` | 3 | ocupado |
| `VFS_ERR_IO` | 4 | erro de E/S |
| `VFS_ERR_NAME_USED` | 5 | nome já registrado/montado |
| `VFS_ERR_NOT_ENOUGH_SPACE` | 6 | tabela de filesystems/volumes cheia |
| `VFS_ERR_VOL_NOT_FOUND` | 7 | volume não encontrado |
| `VFS_ERR_FS_NOT_FOUND` | 8 | filesystem não encontrado |
| `VFS_ERR_OPERATION_NOT_FOUND` | 9 | callback não implementada pelo filesystem |
| `VFS_ERR_UNKNOWN` | 10 | falha sem código mais específico |

As constantes são positivas, mas funções e callbacks devem retornar o valor **negado** em erro (por exemplo, `-VFS_ERR_NOT_FOUND`). `read`/`write` retornam o número de bytes lidos/escritos em caso de sucesso.

## Estruturas

```c
typedef enum vfs_handle_type {
    VFS_HANDLE_FILE,
    VFS_HANDLE_DIR,
} vfs_handle_type_t;

struct vfs_handle {
    void           *ctx;      /* contexto privado do filesystem */
    size_t          offset;   /* posição atual, controlada pelo driver */
    const vfs_vol_t *vfs_vol; /* preenchido pelo VFS em vfs_open */
};

struct vfs_stat {
    size_t           size;
    const char      *name;
    size_t           name_len;
    vfs_handle_type_t type;  /* VFS_HANDLE_FILE ou VFS_HANDLE_DIR */
};

struct vfs_fs {
    char         name[VFS_FILESYSTEM_NAME_LEN];
    vfs_ops_t   *vfs_ops;
};

struct vfs_vol {
    char          name[VFS_VOLUME_NAME_LEN];
    const vfs_fs_t *vfs_fs; /* o volume não modifica o filesystem */
    void         *ctx;      /* contexto devolvido por vfs_ops->mount */
};
```

## Callbacks (`vfs_ops_t`)

```c
int     (*mount)(const void *source, void **ctx);   /* define *ctx */
int     (*unmount)(void *ctx);
int     (*open)(void *ctx, const char *path, vfs_handle_t **out);
int     (*create)(void *ctx, const char *path);
ssize_t (*read)(void *ctx, vfs_handle_t *h, void *dst, size_t n);
ssize_t (*write)(void *ctx, vfs_handle_t *h, const void *src, size_t n);
int     (*stat)(void *ctx, vfs_handle_t *h, vfs_stat_t *s);
int     (*close)(void *ctx, vfs_handle_t *h);
```

As callbacks são **opcionais**: `vfs_check_fs()` valida apenas `fs` não nulo, nome não vazio e `ops` não nulo. Cada operação verifica a sua callback antes de delegar; se ela estiver ausente, retorna `-VFS_ERR_OPERATION_NOT_FOUND`.

## API

```c
vfs_fs_t     *vfs_find_fs(const char *name);
vfs_vol_t    *vfs_find_vol(const char *name);
int           vfs_registry_fs(vfs_fs_t fs);
int           vfs_registry_vol(vfs_vol_t vol);
int           vfs_mount(const char *volname, const char *fsname, const void *source);
vfs_handle_t *vfs_open(const char *path, int *err);
int           vfs_create(const char *path);
ssize_t       vfs_read(vfs_handle_t *h, void *dst, size_t n);
ssize_t       vfs_write(vfs_handle_t *h, const void *src, size_t n);
int           vfs_stat(vfs_handle_t *h, vfs_stat_t *out);
int           vfs_close(vfs_handle_t *h);
int           vfs_unmount(const char *volname);
```

### Registro e montagem

- `vfs_find_fs` / `vfs_find_vol` procuram em toda a tabela, ignorando entradas com `name[0] == 0`, e retornam `NULL` se o nome for nulo ou tiver 8+ caracteres.
- `vfs_registry_fs(fs)` recebe a estrutura **por valor**, rejeita nomes duplicados e retorna o índice em `filesystems[]` ou `-1` em erro.
- `vfs_registry_vol(vol)` recebe a estrutura **por valor**, rejeita nomes duplicados e retorna o índice em `volumes[]` ou `-1` em erro.
- `vfs_mount(volname, fsname, source)` exige `source` não nulo e nome de volume válido; copia o nome até `':'` ou `'\0'` (aceita `"ram"` e `"ram:"`), localiza o filesystem e exige `vfs_ops->mount`. Chama `vfs_ops->mount(source, &ctx)`; se `ctx` ficar nulo, retorna `-VFS_ERR_INVALID`. Em sucesso preenche `vfs_vol_t` e incrementa `num_volumes`.

### Abertura e operações sobre handles

- `vfs_open(path, err)` exige `vol:/caminho`, extrai o nome antes de `':'`, acha o volume e verifica `vfs_ops->open`. Chama `vfs_ops->open(vol->ctx, caminho, &h)` com o caminho **sem o prefixo**. Grava o retorno da callback em `*err` (se `err` não for nulo); se a callback não preencher `h`, grava `-VFS_ERR_UNKNOWN` e retorna `NULL`. Em sucesso, define `h->vfs_vol = vol`.
- `vfs_read` / `vfs_write` / `vfs_close` / `vfs_stat` validam a cadeia `handle → vol → fs → ops → callback` e delegam para a respectiva callback. `read`/`write` também rejeitam `handle` ou buffer nulos e `n == 0`. O VFS **não atualiza** `h->offset`: isso é responsabilidade do filesystem.
- `vfs_create(path)` também exige `vol:/caminho` e passa o caminho **sem o prefixo** para `vfs_ops->create`, verificando `vfs_ops->create` (não `vfs_ops->write`).
- `vfs_unmount(volname)` aceita `"ram"` ou `"ram:/..."`: usa apenas o trecho antes de `':'`. Chama `vfs_ops->unmount(vol->ctx)` e, somente se retornar `VFS_ERR_OK`, decrementa `num_volumes` e libera a entrada do volume (`name[0] = 0`).

## Fluxo típico

1. Preencher `vfs_fs_t` com nome e `vfs_ops_t`.
2. `vfs_registry_fs(fs)`.
3. `vfs_mount("ram", "ramfs", source)` — chama `ops->mount`.
4. Operar com caminhos `ram:/arquivo` (`vfs_open`, `vfs_create`).
5. `vfs_close` / `vfs_unmount`.

## Exemplo prático

```c
/* my_mount, my_open, my_read, my_stat, my_close etc. são implementados
   pelo filesystem; callbacks não usadas podem ficar em NULL. */
static vfs_ops_t my_ops = {
    .mount = my_mount, .unmount = my_unmount,
    .open = my_open, .create = my_create,
    .read = my_read, .write = my_write,
    .stat = my_stat, .close = my_close,
};

vfs_fs_t fs = { .name = "ramfs", .vfs_ops = &my_ops };
if (vfs_registry_fs(fs) < 0)
    return; /* nome duplicado ou tabela cheia */

my_source_t source = {0};
if (vfs_mount("ram", "ramfs", &source) != VFS_ERR_OK)
    return;

int err = VFS_ERR_OK;
vfs_handle_t *h = vfs_open("ram:/hello.txt", &err);
if (h) {
    char buf[32] = {0};
    vfs_read(h, buf, sizeof(buf) - 1);

    vfs_stat_t st;
    if (vfs_stat(h, &st) == VFS_ERR_OK) {
        /* st.type, st.size, st.name */
    }
    vfs_close(h);
} else {
    /* err contém -VFS_ERR_* */
}

vfs_unmount("ram");
```

## Como o caminho é resolvido

- `vfs_open("ram:/hello.txt", &err)` separa `ram` e `/hello.txt` no primeiro `':'`.
- O nome do volume é copiado com `strncpy()` e usado em `vfs_find_vol`.
- O VFS valida FS/ops, chama `vfs_ops->open(ctx, "/hello.txt", &h)` e preenche `h->vfs_vol`.
- O formato do caminho após `':'` é interpretado pelo filesystem; o VFS apenas o repassa. O esqueleto de `ramfs_open()` em `kmain.c`, por exemplo, exige que comece com `'/'`.
- `vfs_create()` exige o prefixo `vol:/caminho`; `vfs_unmount()` aceita `vol` ou `vol:/...`, e `vfs_mount()` aceita `volname` com ou sem `':'`.

## Estado atual e limitações

- Nenhum filesystem é registrado ou montado no boot; `/init.sys` é lido diretamente do initrd (veja [initrd.md](initrd.md)).
- `ramfs_init()` em `kmain.c` não é chamada e não atribui `vfs_ops` (usa `vfs_ops` sem inicializar); `ramfs_open()` não tem corpo.
- Não há syscalls de VFS: a API só é acessível ao kernel.
- `vfs_open()` sobrescreve o erro da callback com `-VFS_ERR_UNKNOWN` quando `h` é nulo.
- `vfs_unmount()` decrementa `num_volumes` mesmo ao desmontar um volume que não seja o último; se houver volumes depois dele, uma próxima montagem pode reaproveitar a entrada de um volume ainda ativo.
- Não há travamento/controle de concorrência nas tabelas globais.
