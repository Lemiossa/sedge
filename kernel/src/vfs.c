/*
 * vfs.c
 * Criado por Matheus Leme da Silva
 * */
#include <io.h>
#include <heap.h>
#include <string.h>
#include <types.h>
#include <vfs.h>

vfs_fs_t filesystems[VFS_FILESYSTEMS];
vfs_vol_t volumes[VFS_VOLUMES];

size_t num_filesystems = 0;
size_t num_volumes = 0;

// Procura um filesystem pelo nome
vfs_fs_t *vfs_find_fs(const char *name) {
	if (!name || strlen(name) >= VFS_FILESYSTEM_NAME_LEN)
		return NULL;

	size_t low = 0;
	size_t high = num_filesystems;

	while (low < high) {
		size_t mid = low + (high - low) / 2;

		vfs_fs_t *fs = &filesystems[mid];
		int cmp = strcmp(name, fs->name);

		if (cmp == 0)
			return fs;

		if (cmp < 0)
			high = mid;
		else
			low = mid + 1;
	}

	return NULL;
}

// Procura um volume pelo nome
vfs_vol_t *vfs_find_vol(const char *name) {
	if (!name || strlen(name) >= VFS_VOLUME_NAME_LEN)
		return NULL;

	size_t low = 0;
	size_t high = num_volumes;

	while (low < high) {
		size_t mid = low + (high - low) / 2;

		vfs_vol_t *vol = &volumes[mid];
		int cmp = strcmp(name, vol->name);

		if (cmp == 0)
			return vol;

		if (cmp < 0)
			high = mid;
		else
			low = mid + 1;
	}

	return NULL;
}

// Verifica se um filesystem é válido
// Retorna 1 se o fs é válido
static inline int vfs_check_fs(const vfs_fs_t *fs) {
	if (!fs)
		return 0;
	if (fs->name[0] == 0)
		return 0;
	if (!fs->vfs_ops)
		return 0;

	return 1;
}

// Verifica se um volume é válido
// Retorna 1 se o fs é válido
static inline int vfs_check_vol(const vfs_vol_t *vol) {
	if (!vol)
		return 0;
	if (vol->name[0] == 0)
		return 0;
	if (!vol->vfs_fs)
		return 0;

	return 1;
}

// Registra um filesystem no vfs
// Retorna o índice dele na lista, -1 em caso de erro
int vfs_registry_fs(vfs_fs_t fs) {
	if (num_filesystems >= VFS_FILESYSTEMS)
		return -1;

	if (!vfs_check_fs(&fs))
		return -1;

	if (vfs_find_fs(fs.name))
		return -1;

	size_t index = 0; 
	while (index < num_filesystems &&
		   strcmp(filesystems[index].name, fs.name) < 0) {
		index++;
	}

	// Abre espaço para o novo filesystem
	for (size_t i = num_filesystems; i > index; i--) {
		filesystems[i] = filesystems[i - 1];
	}
	num_filesystems++;

	return (int)index;
}

// Registra um volume no vfs
// Returna o índice dele na lista, -1 em caso de erro
int vfs_registry_vol(vfs_vol_t vol) {
	if (num_volumes >= VFS_VOLUMES)
		return -1;

	if (!vfs_check_vol(&vol))
		return -1;

	if (vfs_find_vol(vol.name))
		return -1;

	size_t index = 0;
	while (index < num_volumes &&
		   strcmp(volumes[index].name, vol.name) < 0)
		index++;

	// Abre espaço para o novo filesystem
	for (size_t i = num_volumes; i > index; i--) 
		volumes[i] = volumes[i - 1];

	num_volumes++;

	return (int)index;
}

// Monta um sistema de arquivos
int vfs_mount(const char *volname, const char *fsname, const void *source) {
	if (!volname || !source || strlen(volname) >= VFS_VOLUME_NAME_LEN ||
		volname[0] == 0)
		return -VFS_ERR_INVALID;
	if (vfs_find_vol(volname))
		return -VFS_ERR_NAME_USED;
	if (num_volumes >= VFS_VOLUMES)
		return -VFS_ERR_NOT_ENOUGH_SPACE;

	vfs_fs_t *fs = vfs_find_fs(fsname);
	if (!fs)
		return -VFS_ERR_INVALID;
	if (!vfs_check_fs(fs))
		return -VFS_ERR_INVALID;
	if (!fs->vfs_ops->mount)
		return -VFS_ERR_OPERATION_NOT_FOUND;

	char name[VFS_VOLUME_NAME_LEN];

	for (int i = 0; i < VFS_VOLUME_NAME_LEN; i++) {
		if (volname[i] == ':' || volname[i] == 0) {
			name[i] = 0;
			break;
		}
		name[i] = volname[i];
	}

	void *ctx = NULL;

	int ret = fs->vfs_ops->mount(source, &ctx);
	if (ret != VFS_ERR_OK)
		return ret;

	if (!ctx)
		return -VFS_ERR_INVALID;

	vfs_vol_t vol;
	vol.vfs_fs = fs;
	vol.ctx = ctx;
	memcpy(vol.name, name, VFS_VOLUME_NAME_LEN);
	vfs_registry_vol(vol);

	return ret;
}

// Abre um arquivo
vfs_handle_t *vfs_open(const char *path, int *err) {
	if (!path || path[0] == ':') {
		if (err)
			*err = -VFS_ERR_INVALID;
		return NULL;
	}

	const char *p = path;
	char name[VFS_VOLUME_NAME_LEN] = {0};
	char *colon = strchr(path, ':');
	if (!colon) {
		if (err)
			*err = -VFS_ERR_INVALID;
		return NULL;
	}

	size_t volname_len = (size_t)(colon - p);
	if (volname_len == 0 || volname_len >= VFS_VOLUME_NAME_LEN) {
		if (err)
			*err = -VFS_ERR_INVALID;
		return NULL;
	}
	strncpy(name, p, volname_len);

	p = (const char *)(uintptr_t)(colon + 1);
	if (*p == 0) {
		if (err)
			*err = -VFS_ERR_INVALID;
		return NULL;
	}

	vfs_vol_t *vol = vfs_find_vol(name);
	if (!vol) {
		if (err)
			*err = -VFS_ERR_VOL_NOT_FOUND;
		return NULL;
	}
	if (!vfs_check_fs(vol->vfs_fs))
		return NULL;
	if (!vol->vfs_fs->vfs_ops->open) {
		if (err)
			*err = -VFS_ERR_OPERATION_NOT_FOUND;
		return NULL;
	}

	vfs_handle_t *h = NULL;

	int ret = vol->vfs_fs->vfs_ops->open(vol->ctx, p, &h);

	if (err)
		*err = ret;
	if (!h) {
		if (err)
			*err = -VFS_ERR_UNKNOWN;
		return NULL;
	}
	h->vfs_vol = vol;

	return h;
}

// Lê um arquivo/diretório
ssize_t vfs_read(vfs_handle_t *h, void *dst, size_t n) {
	if (!h || !dst || n == 0)
		return -VFS_ERR_INVALID;
	if (!h->vfs_vol)
		return -VFS_ERR_VOL_NOT_FOUND;
	if (!h->vfs_vol->vfs_fs)
		return -VFS_ERR_FS_NOT_FOUND;
	if (!h->vfs_vol->vfs_fs->vfs_ops)
		return -VFS_ERR_OPERATION_NOT_FOUND;
	if (!h->vfs_vol->vfs_fs->vfs_ops->read)
		return -VFS_ERR_OPERATION_NOT_FOUND;
	return h->vfs_vol->vfs_fs->vfs_ops->read(h->vfs_vol->ctx, h, dst, n);
}

// Escreve um arquivo
ssize_t vfs_write(vfs_handle_t *h, const void *src, size_t n) {
	if (!h || !src || n == 0)
		return -VFS_ERR_INVALID;
	if (!h->vfs_vol)
		return -VFS_ERR_VOL_NOT_FOUND;
	if (!h->vfs_vol->vfs_fs)
		return -VFS_ERR_FS_NOT_FOUND;
	if (!h->vfs_vol->vfs_fs->vfs_ops)
		return -VFS_ERR_OPERATION_NOT_FOUND;
	if (!h->vfs_vol->vfs_fs->vfs_ops->write)
		return -VFS_ERR_OPERATION_NOT_FOUND;
	return h->vfs_vol->vfs_fs->vfs_ops->write(h->vfs_vol->ctx, h, src, n);
}

// Cria um arquivo
int vfs_create(const char *path) {
	if (!path || path[0] == ':') {
		return -VFS_ERR_INVALID;
	}

	const char *p = path;
	char name[VFS_VOLUME_NAME_LEN];

	for (int i = 0; i < VFS_VOLUME_NAME_LEN; i++) {
		if (*p == ':') {
			name[i] = 0;
			break;
		}
		if (i == VFS_VOLUME_NAME_LEN - 1)
			return -VFS_ERR_INVALID; // Ultrapassou o número de caracteres do
									 // nome do volume sem encontrar ':'

		name[i] = *p++;
	}

	p++; // p == index(':') + 1
	if (*p == 0)
		return -VFS_ERR_INVALID;

	vfs_vol_t *vol = vfs_find_vol(name);
	if (!vol)
		return -VFS_ERR_VOL_NOT_FOUND;
	if (!vfs_check_fs(vol->vfs_fs))
		return -VFS_ERR_INVALID;

	if (!vol->vfs_fs)
		return -VFS_ERR_FS_NOT_FOUND;
	if (!vol->vfs_fs->vfs_ops)
		return -VFS_ERR_OPERATION_NOT_FOUND;
	if (!vol->vfs_fs->vfs_ops->create)
		return -VFS_ERR_OPERATION_NOT_FOUND;

	return vol->vfs_fs->vfs_ops->create(vol->ctx, p);
}

// Fecha um arquivo
int vfs_close(vfs_handle_t *h) {
	if (!h)
		return -VFS_ERR_INVALID;
	if (!h->vfs_vol)
		return -VFS_ERR_VOL_NOT_FOUND;
	if (!h->vfs_vol->vfs_fs)
		return -VFS_ERR_FS_NOT_FOUND;
	if (!h->vfs_vol->vfs_fs->vfs_ops)
		return -VFS_ERR_OPERATION_NOT_FOUND;
	if (!h->vfs_vol->vfs_fs->vfs_ops->close)
		return -VFS_ERR_OPERATION_NOT_FOUND;
	return h->vfs_vol->vfs_fs->vfs_ops->close(h->vfs_vol->ctx, h);
}

// Pega stat de um arquivo
int vfs_stat(vfs_handle_t *h, vfs_stat_t *out) {
	if (!h || !out)
		return -VFS_ERR_INVALID;
	if (!h->vfs_vol)
		return -VFS_ERR_VOL_NOT_FOUND;
	if (!h->vfs_vol->vfs_fs)
		return -VFS_ERR_FS_NOT_FOUND;
	if (!h->vfs_vol->vfs_fs->vfs_ops)
		return -VFS_ERR_OPERATION_NOT_FOUND;
	if (!h->vfs_vol->vfs_fs->vfs_ops->stat)
		return -VFS_ERR_OPERATION_NOT_FOUND;
	return h->vfs_vol->vfs_fs->vfs_ops->stat(h->vfs_vol->ctx, h, out);
}

// Desmonta um volume
int vfs_unmount(const char *volname) {
	if (num_volumes == 0 || !volname || volname[0] == 0)
		return -VFS_ERR_INVALID;

	const char *colon = strchr(volname, ':');
	const char *end = (colon ? colon : strchr(volname, '\0'));
	size_t len = (size_t)((uintptr_t)end - (uintptr_t)volname);
	if (len >= VFS_VOLUME_NAME_LEN)
		return -VFS_ERR_INVALID;

	char name[VFS_VOLUME_NAME_LEN];
	memcpy(name, volname, len);
	name[len] = 0;

	vfs_vol_t *vol = vfs_find_vol(name);
	if (!vol)
		return -VFS_ERR_VOL_NOT_FOUND;
	if (!vol->vfs_fs)
		return -VFS_ERR_FS_NOT_FOUND;
	if (!vol->vfs_fs->vfs_ops || !vol->vfs_fs->vfs_ops->unmount)
		return -VFS_ERR_OPERATION_NOT_FOUND;

	int ret = vol->vfs_fs->vfs_ops->unmount(vol->ctx);

	if (ret != VFS_ERR_OK)
		return ret;

	flags_t flags = read_flags();
	disable_interrupts();
	// Mover todos os outros volumes pra trás
	size_t index = vol - volumes;
	for (size_t i = index; i < num_volumes - 1; i++) {
		volumes[i] = volumes[i + 1];
	}
	write_flags(flags);

	num_volumes--;
	vol->name[0] = 0;

	return VFS_ERR_OK;
}
