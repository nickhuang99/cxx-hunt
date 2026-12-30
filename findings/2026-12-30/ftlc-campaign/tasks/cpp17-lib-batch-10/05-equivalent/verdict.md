# 05-equivalent

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::equivalent`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 按底层 stat 身份（设备+inode）比较两路径是否指同一文件，而非按路径文本

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/equivalent.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

equivalent 对硬链接=1、符号链接指向同文件=1、内容相同但不同 inode 的两文件=0、自身=1；缺失路径 ec 置位返回 false 且无 ec 重载抛 filesystem_error

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='hardlink=1\nsymlink_target=1\ndiff_files=0\nself=1\nmissing=0 ec=1\nmissing_threw=1\n' md5=fae16594bd86
clang cc=0 run=0 stdout='hardlink=1\nsymlink_target=1\ndiff_files=0\nself=1\nmissing=0 ec=1\nmissing_threw=1\n' md5=fae16594bd86
ftlc  cc=0 run=0 stdout='hardlink=1\nsymlink_target=1\ndiff_files=0\nself=1\nmissing=0 ec=1\nmissing_threw=1\n' md5=fae16594bd86
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=fae16594bd86（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。
