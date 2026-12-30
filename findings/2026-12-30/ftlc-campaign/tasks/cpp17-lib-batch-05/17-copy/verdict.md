# 17-copy

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::copy`
- paper/DR: P0218R1 / LWG 2682, LWG 3013
- 为什么引入: 按 copy_options 拷贝文件/目录树（recursive/copy_symlinks/create_symlinks/directories_only 等）。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/copy.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.copy.html

## 实测用例（case.cpp）

recursive 拷贝目录树并列出结果、文件内容、非递归只拷顶层、目标已存在置 ec、skip_existing、overwrite_existing、符号链接处理、自拷贝报错。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='rec ec=0 list=f.txt,sub/,sub/g.txt,\ncontent=5\nflat ec=0 f=1 sub=0\nexists_ec=1\nskip_ec=0\now_ec=0\nsym=1 ec=0\nself_ec=1\n' md5=80ef41efa310
clang cc=0 run=0 stdout='rec ec=0 list=f.txt,sub/,sub/g.txt,\ncontent=5\nflat ec=0 f=1 sub=0\nexists_ec=1\nskip_ec=0\now_ec=0\nsym=1 ec=0\nself_ec=1\n' md5=80ef41efa310
ftlc  cc=0 run=0 stdout='rec ec=0 list=f.txt,sub/,sub/g.txt,\ncontent=5\nflat ec=0 f=1 sub=0\nexists_ec=1\nskip_ec=0\now_ec=0\nsym=1 ec=0\nself_ec=1\n' md5=80ef41efa310
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 80ef41efa310。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
