# 08-file-type

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::file_type`
- paper/DR: P0218R1
- 为什么引入: 枚举 class file_type 标识文件种类（none/not_found/regular/directory/symlink/block/character/fifo/socket/unknown），值互异。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/file_type.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.enum.file.type.html

## 实测用例（case.cpp）

10 个枚举值互异、switch 全覆盖、status/symlink_status 的实际类型、missing=not_found、is_socket 反例。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='distinct=1 1 1 1\nknown=1 1\nreg=1 dir=1 sym=1 nf=1\nis_socket_false=1\n' md5=e63405c3168c
clang cc=0 run=0 stdout='distinct=1 1 1 1\nknown=1 1\nreg=1 dir=1 sym=1 nf=1\nis_socket_false=1\n' md5=e63405c3168c
ftlc  cc=0 run=0 stdout='distinct=1 1 1 1\nknown=1 1\nreg=1 dir=1 sym=1 nf=1\nis_socket_false=1\n' md5=e63405c3168c

## probe_sizeof.cpp
gcc   cc=0 run=0 stdout='sizeof_file_type=1\nsizeof_perms=4 sizeof_copy_options=2 sizeof_perm_options=4 sizeof_directory_options=1\n' md5=bc13ef8c5976
clang cc=0 run=0 stdout='sizeof_file_type=1\nsizeof_perms=4 sizeof_copy_options=2 sizeof_perm_options=4 sizeof_directory_options=1\n' md5=bc13ef8c5976
ftlc  cc=0 run=0 stdout='sizeof_file_type=4\nsizeof_perms=4 sizeof_copy_options=2 sizeof_perm_options=4 sizeof_directory_options=1\n' md5=ba53bf606c6d
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 e63405c3168c。探针 probe_sizeof.cpp: sizeof(file_type) gcc=clang=1（libstdc++ 声明 : signed char）vs ftlc=4（无固定底层类型即 int）；标准 [fs.enum.file.type] 只规定值互异、未固定底层类型 → 实现自由，不算 DIFF，仅记录（perms/copy_options/perm_options/directory_options 的 sizeof 三方都一致 4/2/4/1）。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
