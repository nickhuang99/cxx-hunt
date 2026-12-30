# 06-file-status

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::file_status`
- paper/DR: P0218R1
- 为什么引入: 文件类型+权限的小值类型，status()/symlink_status() 的返回值，带 exists/is_regular_file/is_directory/is_other/status_known 辅助函数。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/file_status.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.class.file.status.html

## 实测用例（case.cpp）

默认构造 (none,unknown=65535)、带参构造、type()/permissions() setter、status/symlink_status 跟随 vs 不跟随、缺失=not_found 且不置 ec、辅助函数。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='default=0,65535\ntype=1 perm=1\nset=1 1\nstatus=1 ec=0 sym=1\ndir=1\nmissing type_nf=1 ec=2\nsym=1 target=1\nexists=1 isreg=1 isdir=0 isother=0 known=1\nisother_dir=0\n' md5=a9713d760c26
clang cc=0 run=0 stdout='default=0,65535\ntype=1 perm=1\nset=1 1\nstatus=1 ec=0 sym=1\ndir=1\nmissing type_nf=1 ec=2\nsym=1 target=1\nexists=1 isreg=1 isdir=0 isother=0 known=1\nisother_dir=0\n' md5=a9713d760c26
ftlc  cc=0 run=0 stdout='default=0,65535\ntype=1 perm=1\nset=1 1\nstatus=1 ec=0 sym=1\ndir=1\nmissing type_nf=1 ec=2\nsym=1 target=1\nexists=1 isreg=1 isdir=0 isother=0 known=1\nisother_dir=0\n' md5=a9713d760c26
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 a9713d760c26。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
