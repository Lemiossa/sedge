# VFS

O VFS é a camada que resolve caminhos no formato `volume:/caminho` e delega operações para o filesystem montado.

## Estruturas

Arquivos: `kernel/include/vfs.h`, `kernel/src/vfs.c` (base: último commit).

```c
#define VFS_FILESYSTEM_NAME_LEN 8
#define VFS_VOLUME_NAME_LEN     8
#define VFS_VOLUMES             64
#define VFS_FILESYSTEMS         16
```

- `fs_t`: nome + `ops_t *`.
- `vol_t`: nome, `const fs_t *fs`, `void *ctx`.
- `handle_t`: `ctx`, `offset`, `const vol_t *vol`.
- `stat_t`: `size`, `name`, `name_len`, `type` (`VFS_HANDLE_FILE|VFS_HANDLE_DIR`).

## Callbacks (`ops_t`)

```c
int     (*mount)(const void *source, void **ctx);
int     (*unmount)(void *ctx);
int     (*open)(void *ctx, const char *path, handle_t **out);
int     (*create)(void *ctx, const char *path);
ssize_t (*read)(void *ctx, handle_t *h, void *dst, size_t n);
ssize_t (*write)(void *ctx, handle_t *h, const void *src, size_t n);
int     (*stat)(void *ctx, handle_t *h, stat_t *s);
int     (*close)(void *ctx, handle_t *h);
```

Callbacks retornam `-VFS_ERR_*` em erro.

## Erros

`VFS_ERR_OK, INVALID, NOT_FOUND, BUSY, IO, NAME_USED, NOT_ENOUGH_SPACE, VOL_NOT_FOUND, FS_NOT_FOUND, OPERATION_NOT_FOUND`.

## API

```c
int       vfs_registry_fs(fs_t fs);
int       vfs_mount(const char *volname, const char *fsname, const void *source);
handle_t *vfs_open(const char *path, int *err);
int       vfs_create(const char *path);
ssize_t   vfs_read(handle_t *h, void *dst, size_t n);
ssize_t   vfs_write(handle_t *h, const void *src, size_t n);
int       vfs_stat(handle_t *h, stat_t *out);
int       vfs_close(handle_t *h);
int       vfs_unmount(const char *volname);
```

## Fluxo típico

1. Preencher `fs_t` com nome e `ops`.
2. `vfs_registry_fs(fs)`.
3. `vfs_mount("ram", "ramfs", source)` — chama `ops->mount`.
4. Usar caminhos `ram:/arquivo`.
5. `vfs_close` / `vfs_unmount`.

## Exemplo prático

```c
static int my_mount(const void *source, void **ctx) {
    (void)source;
    *ctx = my_ctx;
    return VFS_ERR_OK;
}

static ops_t my_ops = {
    .mount = my_mount, .unmount = my_unmount,
    .open = my_open, .create = my_create,
    .read = my_read, .write = my_write,
    .stat = my_stat, .close = my_close,
};

fs_t fs = { .name = "ramfs", .ops = &my_ops };
vfs_registry_fs(fs);
vfs_mount("ram", "ramfs", NULL);

int err = 0;
handle_t *h = vfs_open("ram:/hello.txt", &err);
if (h) {
    char buf[32] = {0};
    vfs_read(h, buf, sizeof(buf));
    vfs_close(h);
}

vfs_unmount("ram");
```

## Como o caminho é resolvido

- `vfs_open("ram:/hello.txt", &err)` separa `ram` e `/hello.txt`.
- Procura o volume `ram`, valida FS/ops e chama `ops->open(ctx, "/hello.txt", &h)`.
- No sucesso, o VFS seta `h->vol = vol` e retorna o handle.
