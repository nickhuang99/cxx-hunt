# 06-file_size

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::file_size`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 按 POSIX stat 的 st_size 取常规文件大小，目录/错误情况返回 -1

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/file_size.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

file_size 常规文件=123、经符号链接跟随=123；目录与缺失路径返回 uintmax_t(-1) 且 ec 置位；抛异常重载生效

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='size=123\nsym_size=123\ndir=18446744073709551615 ec_ok=1\nmissing=18446744073709551615 ec_ok=1\nthrew=1\n' md5=af517f0f1902
clang cc=0 run=0 stdout='size=123\nsym_size=123\ndir=18446744073709551615 ec_ok=1\nmissing=18446744073709551615 ec_ok=1\nthrew=1\n' md5=af517f0f1902
ftlc  cc=0 run=0 stdout='size=123\nsym_size=123\ndir=18446744073709551615 ec_ok=1\nmissing=18446744073709551615 ec_ok=1\nthrew=1\n' md5=af517f0f1902
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=af517f0f1902（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。
