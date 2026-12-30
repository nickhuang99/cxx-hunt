# 20-is_empty

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::is_empty`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 判定常规文件是否 size==0 或目录是否只含 . / ..（POSIX 空目录语义）

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/is_empty.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

is_empty 空文件=1、非空文件=0、空目录=1、含子目录=0、指向空文件的符号链接=1、指向非空文件=0；缺失 ec 置位返回 false 并抛重载生效

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='empty_file=1 full_file=0\nempty_dir=1 nonempty_dir=0\nsym_to_empty=1 sym_to_full=0\nmissing=0 ec_ok=1\nthrew=1\n' md5=c31cf891ff81
clang cc=0 run=0 stdout='empty_file=1 full_file=0\nempty_dir=1 nonempty_dir=0\nsym_to_empty=1 sym_to_full=0\nmissing=0 ec_ok=1\nthrew=1\n' md5=c31cf891ff81
ftlc  cc=0 run=0 stdout='empty_file=1 full_file=0\nempty_dir=1 nonempty_dir=0\nsym_to_empty=1 sym_to_full=0\nmissing=0 ec_ok=1\nthrew=1\n' md5=c31cf891ff81
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=c31cf891ff81（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。
