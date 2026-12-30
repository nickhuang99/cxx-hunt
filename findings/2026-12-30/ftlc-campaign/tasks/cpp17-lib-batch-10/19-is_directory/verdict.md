# 19-is_directory

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::is_directory`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 判定路径是否为目录（S_ISDIR），跟随符号链接解析

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/is_directory.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

is_directory 对目录/子目录=1、常规文件=0、指向目录的符号链接=1（status 跟随）、symlink_status 上=0、悬空链接与缺失=0；ec 置位

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='dir=1 sub=1\nfile=0\nsym_to_dir=1 symstatus_is_dir=0\ndangling=0 missing=0\nec_ok=1 status_agree=1\n' md5=878a43077444
clang cc=0 run=0 stdout='dir=1 sub=1\nfile=0\nsym_to_dir=1 symstatus_is_dir=0\ndangling=0 missing=0\nec_ok=1 status_agree=1\n' md5=878a43077444
ftlc  cc=0 run=0 stdout='dir=1 sub=1\nfile=0\nsym_to_dir=1 symstatus_is_dir=0\ndangling=0 missing=0\nec_ok=1 status_agree=1\n' md5=878a43077444
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=878a43077444（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。
