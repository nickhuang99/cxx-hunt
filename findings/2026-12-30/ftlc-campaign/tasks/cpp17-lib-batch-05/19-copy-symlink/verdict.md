# 19-copy-symlink

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::copy_symlink`
- paper/DR: P0218R1
- 为什么引入: 复制符号链接本身（新建指向同一目标的链接），不拷贝目标内容。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/copy_symlink.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.copy.symlink.html

## 实测用例（case.cpp）

create_symlink 后 copy_symlink 得新符号链接且 read 目标一致、目录符号链接、对常规文件 copy_symlink 报错、目标已存在/源缺失置 ec、抛异常重载。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='create_ec=0 is_sym=1\ncopy_ec=0 is_sym=1 target=f.txt\nreadable=1\ndirsym_ec=0 is_sym=1 is_dir=1\nnonsym_ec=1 created=0\nexists_ec=1\nmissing_ec=1\nthrew=1\n' md5=6c4d0e5c1ae9
clang cc=0 run=0 stdout='create_ec=0 is_sym=1\ncopy_ec=0 is_sym=1 target=f.txt\nreadable=1\ndirsym_ec=0 is_sym=1 is_dir=1\nnonsym_ec=1 created=0\nexists_ec=1\nmissing_ec=1\nthrew=1\n' md5=6c4d0e5c1ae9
ftlc  cc=0 run=0 stdout='create_ec=0 is_sym=1\ncopy_ec=0 is_sym=1 target=f.txt\nreadable=1\ndirsym_ec=0 is_sym=1 is_dir=1\nnonsym_ec=1 created=0\nexists_ec=1\nmissing_ec=1\nthrew=1\n' md5=6c4d0e5c1ae9
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 6c4d0e5c1ae9。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
