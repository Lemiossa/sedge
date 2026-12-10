#ifndef VFS_H
#define VFS_H
#include <types.h>

#define VFS_FILESYSTEM_NAME_LEN 8
#define VFS_VOLUME_NAME_LEN 8

#define VFS_VOLUMES 16
#define VFS_FILESYSTEMS 8

enum vfs_err {
	VFS_ERR_OK = 0,
	VFS_ERR_INVALID,
	VFS_ERR_NOT_FOUND,
	VFS_ERR_BUSY,
	VFS_ERR_IO,
	VFS_ERR_NAME_USED,
	VFS_ERR_NOT_ENOUGH_SPACE,
	VFS_ERR_VOL_NOT_FOUND,
	VFS_ERR_FS_NOT_FOUND,
	VFS_ERR_OPERATION_NOT_FOUND,
	VFS_ERR_UNKNOWN,
};

enum vfs_handle_type {
	VFS_HANDLE_FILE,
	VFS_HANDLE_DIR,
};

typedef enum 	vfs_err 		vfs_err_t;
typedef enum 	vfs_handle_type vfs_handle_type_t;
typedef struct 	vfs_handle 		vfs_handle_t;
typedef struct 	vfs_vol 		vfs_vol_t;
typedef struct 	vfs_ops 		vfs_ops_t;
typedef struct 	vfs_fs 			vfs_fs_t;
typedef struct 	vfs_stat 		vfs_stat_t;

// VFS
struct vfs_handle {
	void *ctx;
	size_t offset;
	const vfs_vol_t *vfs_vol;
};

struct vfs_stat {
	size_t size;
	const char *name;
	size_t name_len;
	vfs_handle_type_t type;
};

struct vfs_ops {
	int (*mount)(const void *source,
				 void **ctx);  // Deve retornar um código de erro e definir o
							   // ponteiro em *ctx(passado como void **ctx)
							   // para o contexto de handlesystem.
	int (*unmount)(void *ctx); // Deve liberar qualquer coisa do
							   // handlesystem e retornar o código de erro
	int (*open)(void *ctx, const char *path,
				vfs_handle_t **out); // Deve retornar um código de erro
								 // *e definir (vfs_handle *) em *out
								 // *out = (vfs_handle_t *)vfs_handle;
	int (*create)(void *ctx,
				  const char *path); // Deve retornar o código de erro
	ssize_t (*read)(void *ctx, vfs_handle_t *h, void *dst,
					size_t n); // Deve retornar um código de erro negativo ou o
							   // número de bytes positivo
	ssize_t (*write)(void *ctx, vfs_handle_t *h, const void *src,
					 size_t n); // Deve retornar um código de erro negativo ou o
								// número de bytes positivo
	int (*stat)(void *ctx, vfs_handle_t *h,
				vfs_stat_t *s); // Deve retornar um código de erro negativo
	int (*close)(void *ctx, vfs_handle_t *h);
	// PARA TODOS OS CÓDIGOS DE ERRO, DEVE RETORNAR -ERRO.
	// Ex: "return -VFS_ERR_NOT_FOUND;"
};

struct vfs_fs {
	char name[VFS_FILESYSTEM_NAME_LEN];
	vfs_ops_t *vfs_ops;
};

struct vfs_vol {
	char
		name[VFS_VOLUME_NAME_LEN]; // Isso é mais flexivel que indexado
								   // No indexado poderia usar até 36 caracteres
								   // com nome, isso permite coisas como
								   // fd0:/config.cfg ao invés de A:/config.cfg
								   // Também deve ser terminado com 0
	const vfs_fs_t
		*vfs_fs; // Um handlesystem NUNCA deve ser modificado através do volume,
			 // deve ser modificado apenas pela propria lista de handlesystems
	void *ctx;
};

// Para vfs_fs e vfs_vol: se o name[0] for 0, o vfs_fs/vfs_vol está livre

// Procura um filesystem pelo nome
vfs_fs_t *vfs_find_fs(const char *name);
// Procura um volume pelo nome
vfs_vol_t *vfs_find_vol(const char *name);
// Registra um filesystem no vfs
// Retorna o índice dele na lista, -1 em caso de erro
int vfs_registry_fs(vfs_fs_t vfs_fs);
// Registra um volume no vfs
// Returna o índice dele na lista, -1 em caso de erro
int vfs_registry_vol(vfs_vol_t vfs_vol);

// Monta um volume
int vfs_mount(const char *volname, const char *fsname, const void *source);
// Abre um arquivo
vfs_handle_t *vfs_open(const char *path, int *vfs_err);
// Lê um arquivo/diretório
ssize_t vfs_read(vfs_handle_t *h, void *dst, size_t n);
// Escreve um arquivo
ssize_t vfs_write(vfs_handle_t *h, const void *src, size_t n);
// Cria um arquivo
int vfs_create(const char *path);
// Fecha um arquivo
int vfs_close(vfs_handle_t *h);
// Pega vfs_stat de um arquivo
int vfs_stat(vfs_handle_t *h, vfs_stat_t *out);
// Desmonta um volume
int vfs_unmount(const char *volname);

#endif // VFS_H
