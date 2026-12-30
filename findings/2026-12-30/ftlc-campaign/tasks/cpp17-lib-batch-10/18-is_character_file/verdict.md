# 18-is_character_file

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::is_character_file`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 判定文件是否为字符设备（S_ISCHR）

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/is_character_file.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

is_character_file 对字符设备 /dev/null=1、块设备 /dev/sda=0、常规文件/目录=0；path 与 file_status 重载一致；缺失返回 false 且 ec 置位

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='char_dev=1 block_dev=0 reg=0 dir=0\nstatus_agree=1\nmissing=0 missing_ec=1\n' md5=bbf97e904b89
clang cc=0 run=0 stdout='char_dev=1 block_dev=0 reg=0 dir=0\nstatus_agree=1\nmissing=0 missing_ec=1\n' md5=bbf97e904b89
ftlc  cc=0 run=0 stdout='char_dev=1 block_dev=0 reg=0 dir=0\nstatus_agree=1\nmissing=0 missing_ec=1\n' md5=bbf97e904b89
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=bbf97e904b89（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。
