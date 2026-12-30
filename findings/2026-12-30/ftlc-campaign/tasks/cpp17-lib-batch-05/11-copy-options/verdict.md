# 11-copy-options

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::copy_options`
- paper/DR: P0218R1
- 为什么引入: copy()/copy_file() 的选项位掩码（skip/overwrite/update_existing、recursive、copy_symlinks/skip_symlinks、directories_only、create_symlinks/hard_links）。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/copy_options.html
- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/copy_file.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.enum.copy.opts.html

## 实测用例（case.cpp）

copy_file: none/missing、none/exists 报错、skip_existing、overwrite_existing、update_existing；copy_options 位运算；copy(recursive|directories_only) 只建目录不拷文件。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='a=1 ec=0\nexists_ec=1 17\nskip=0-0-3\now=1-0-11\nupd=0-0\nbm=1-1-1\nnone=1\ndirs_only=0-1-0\n' md5=7d4b875e1c16
clang cc=0 run=0 stdout='a=1 ec=0\nexists_ec=1 17\nskip=0-0-3\now=1-0-11\nupd=0-0\nbm=1-1-1\nnone=1\ndirs_only=0-1-0\n' md5=7d4b875e1c16
ftlc  cc=0 run=0 stdout='a=1 ec=0\nexists_ec=1 17\nskip=0-0-3\now=1-0-11\nupd=0-0\nbm=1-1-1\nnone=1\ndirs_only=0-1-0\n' md5=7d4b875e1c16
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 7d4b875e1c16。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
