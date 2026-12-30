# 12-rename

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::rename`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 标准化 POSIX rename，同文件系统移动/改名

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/rename.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

rename 重命名后源消失内容保留；覆盖已存在目的文件（POSIX replace）；缺失源或父目录缺失置 ec 且抛重载生效；整目录重命名成功

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='mv=1 a_gone=0 content=5 ec=0\nreplace=1 b_gone=0 size=5\nmissing_ec=1 z=0\nthrew=1\nbadparent_ec=1 c_alive=1\ndir_mv=1 d1_gone=0 sub=1\n' md5=9590cf034f86
clang cc=0 run=0 stdout='mv=1 a_gone=0 content=5 ec=0\nreplace=1 b_gone=0 size=5\nmissing_ec=1 z=0\nthrew=1\nbadparent_ec=1 c_alive=1\ndir_mv=1 d1_gone=0 sub=1\n' md5=9590cf034f86
ftlc  cc=0 run=0 stdout='mv=1 a_gone=0 content=5 ec=0\nreplace=1 b_gone=0 size=5\nmissing_ec=1 z=0\nthrew=1\nbadparent_ec=1 c_alive=1\ndir_mv=1 d1_gone=0 sub=1\n' md5=9590cf034f86
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=9590cf034f86（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。
