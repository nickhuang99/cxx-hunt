# 01-create_hard_link

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::create_hard_link`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 把 POSIX link() 标准化进标准库，创建硬链接（同一 inode 的新目录项）

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/create_hard_link.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

create_hard_link 建硬链接（同 inode、nlink=2、equivalent、共享 size 10），目标已存在 ec=17（EEXIST），父目录缺失报错，缺路径抛 filesystem_error code=2（ENOENT）

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='link ec=0 same_ino=1 nlink=2\nsize_b=10\nmissing=0 ec=2\nexists_overwrite ec=17\nbadparent=1\nthrow_code=2\nthrew=1\n' md5=0e83bed40c92
clang cc=0 run=0 stdout='link ec=0 same_ino=1 nlink=2\nsize_b=10\nmissing=0 ec=2\nexists_overwrite ec=17\nbadparent=1\nthrow_code=2\nthrew=1\n' md5=0e83bed40c92
ftlc  cc=0 run=0 stdout='link ec=0 same_ino=1 nlink=2\nsize_b=10\nmissing=0 ec=2\nexists_overwrite ec=17\nbadparent=1\nthrow_code=2\nthrew=1\n' md5=0e83bed40c92
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=0e83bed40c92（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。
