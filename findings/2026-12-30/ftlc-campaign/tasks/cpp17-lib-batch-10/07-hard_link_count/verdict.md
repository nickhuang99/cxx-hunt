# 07-hard_link_count

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::hard_link_count`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 读 POSIX stat 的 st_nlink，了解文件的硬链接数

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/hard_link_count.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

hard_link_count 初始 1，建 2 个硬链接后 3，删一个回 2；缺失路径 ec 置位且抛重载生效

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='init=1\nafter2=3 ec=0\nafter_rm=2\nmissing_ec=1\nthrew=1\n' md5=64959c4ac504
clang cc=0 run=0 stdout='init=1\nafter2=3 ec=0\nafter_rm=2\nmissing_ec=1\nthrew=1\n' md5=64959c4ac504
ftlc  cc=0 run=0 stdout='init=1\nafter2=3 ec=0\nafter_rm=2\nmissing_ec=1\nthrew=1\n' md5=64959c4ac504
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=64959c4ac504（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。
