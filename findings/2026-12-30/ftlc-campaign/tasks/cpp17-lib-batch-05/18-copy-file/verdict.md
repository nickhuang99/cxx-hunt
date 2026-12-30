# 18-copy-file

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::copy_file`
- paper/DR: P0218R1 / LWG 3014
- 为什么引入: 拷贝单个常规文件，按 copy_options（skip/overwrite/update_existing）处理目标已存在。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/copy_file.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.copy.file.html

## 实测用例（case.cpp）

新目标拷贝出 10 字节、目标存在抛 filesystem_error、skip_existing 返回 false 不改、overwrite_existing、update_existing（目标更新则 false）、缺失源/目录源置 ec。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='copy=1 ec=0 size=10\nthrew=1\nskip=0 ec=0\now=1 ec=0 size=10\nupd_newer=0 ec=0\nupd_older=0 ec=0\nmissing=0 ec=1\ndir=0 ec=1\n' md5=b277be0d75c7
clang cc=0 run=0 stdout='copy=1 ec=0 size=10\nthrew=1\nskip=0 ec=0\now=1 ec=0 size=10\nupd_newer=0 ec=0\nupd_older=0 ec=0\nmissing=0 ec=1\ndir=0 ec=1\n' md5=b277be0d75c7
ftlc  cc=0 run=0 stdout='copy=1 ec=0 size=10\nthrew=1\nskip=0 ec=0\now=1 ec=0 size=10\nupd_newer=0 ec=0\nupd_older=0 ec=0\nmissing=0 ec=1\ndir=0 ec=1\n' md5=b277be0d75c7
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 b277be0d75c7。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
