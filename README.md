# Sedge

Um sistema operacional hobby simples para a arquitetura x86.

## Documentação

A documentação técnica completa está em [`docs/`](docs/README.md):

- [Visão geral](docs/visao-geral.md) e [sequência de inicialização do kernel](docs/kernel.md)
- [Bootloader](docs/bootloader.md), [build](docs/build.md) e [initrd](docs/initrd.md)
- [Arquitetura i686](docs/arquitetura-i686.md), [interrupções](docs/interrupcoes.md), [memória](docs/memoria.md) e [escalonador](docs/escalonador.md)
- [Syscalls](docs/syscalls.md), [IPC](docs/ipc.md), [VFS](docs/vfs.md) e [biblioteca comum](docs/biblioteca.md)
- [Saída e debug](docs/saida-e-debug.md), [glossário](docs/glossario.md) e [estado atual](docs/estado-atual.md)

## Requisitos para compilar

### Obrigatório
- NASM
- dosfstools
- mtools
- GCC cruzado para i686-elf (com libgcc) e binutils
- Python 3

### Opcional
- QEMU (para testes)
- GDB cruzado (para depuração)

## Requesitos para rodar

- Uma CPU 386+ 
- Uma BIOS com INT 13h extensions

## Compilação

```bash
make
```

Isso produz `build/images/Sedge_i686-<versão>[_debug].img`, em que `<versão>` vem
da variável `VERSION` no `Makefile` da raiz. Tanto o kernel quanto o bootloader
recebem as macros `NAME` e `VERSION` em tempo de compilação.

## Execução

```bash
make qemu
```

Para o QEMU sem interface gráfica:

```bash
make qemu-ng
```

## Limpeza

```bash
make clean
```

## Suporte a editores

O `compile_commands.json` contém as flags exatas usadas para compilar cada
unidade de tradução do kernel, da biblioteca e dos dois estágios do bootloader.
Ele é mantido manualmente na raiz do repositório, para que editores como o
`clangd` resolvam os includes, as macros `NAME`/`VERSION` e a arquitetura
alvo sem nenhuma ferramenta extra.

Os caminhos são absolutos, então o arquivo só corresponde à máquina em que foi
escrito (por isso ele está no git-ignore). Quando o projeto é movido, ou quando
um novo arquivo-fonte é adicionado a uma das listas `SRC` dos Makefiles, a
entrada também precisa ser atualizada manualmente.

## Compilador cruzado

Dependências para compilar o compilador cruzado:
- make
- bison
- flex
- gmp
- mpc
- mpfr
- texinfo
- isl (opcional)

Para mais informações, consulte o [Guia de Instalação do GCC](https://gcc.gnu.org/install/).

Os comandos abaixo são um modelo: defina as versões que deseja usar antes de executá-los.

### binutils
```bash
BINUTILS_VERSION=<versão>
mkdir -p ~/cross
cd ~/cross
wget "https://ftp.gnu.org/gnu/binutils/binutils-${BINUTILS_VERSION}.tar.gz"
tar -xvf "binutils-${BINUTILS_VERSION}.tar.gz"
cd "binutils-${BINUTILS_VERSION}"
mkdir build
cd build
../configure --target=i686-elf \
  --prefix="/usr/local" \
  --with-sysroot \
  --disable-nls \
  --disable-werror \
  --enable-default-execstack=no
make -j$(nproc)
sudo make install
```

### gcc
```bash
GCC_VERSION=<versão>
cd ~/cross
wget "https://ftp.gnu.org/gnu/gcc/gcc-${GCC_VERSION}/gcc-${GCC_VERSION}.tar.gz"
tar -xvf "gcc-${GCC_VERSION}.tar.gz"
cd "gcc-${GCC_VERSION}"
mkdir build
cd build
../configure \
  --target=i686-elf \
  --prefix="/usr/local" \
  --disable-nls \
  --enable-languages=c \
  --without-headers \
  --enable-initfini-array
make -j$(nproc) all-gcc
sudo make install-gcc
make -j$(nproc) all-target-libgcc
sudo make install-target-libgcc
```

### gdb
```bash
GDB_VERSION=<versão>
cd ~/cross
wget "https://ftp.gnu.org/gnu/gdb/gdb-${GDB_VERSION}.tar.gz"
tar -xvf "gdb-${GDB_VERSION}.tar.gz"
cd "gdb-${GDB_VERSION}"
mkdir build
cd build
../configure --target=i686-elf \
  --prefix="/usr/local" \
  --with-sysroot \
  --disable-nls \
  --disable-werror \
  --enable-default-execstack=no
make -j$(nproc)
sudo make install
```

## Tradução

O projeto adota o português brasileiro para código e documentação; nomes de funções e variáveis permanecem em inglês. A tradução inicial foi feita com auxílio de inteligência artificial.

## Licença

MIT
