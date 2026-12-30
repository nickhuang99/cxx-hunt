# 17-is_block_file

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::is_block_file`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 判定文件是否为块设备（S_ISBLK），与 is_character_file 等谓词一起标准化 file_type

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/is_block_file.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

is_block_file 对块设备 /dev/sda=1、字符设备 /dev/null=0、常规文件/目录=0；path 与 file_status 重载一致；缺失路径返回 false 且 ec 置位（file_status 重载不置 ec）

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='block_dev=1 char_dev=0 reg=0 dir=0\nstatus_agree=1\nmissing=0 missing_ec=1\nd=0 d_ec=0\n' md5=9dd61ec38619
clang cc=0 run=0 stdout='block_dev=1 char_dev=0 reg=0 dir=0\nstatus_agree=1\nmissing=0 missing_ec=1\nd=0 d_ec=0\n' md5=9dd61ec38619
ftlc  cc=0 run=0 stdout='block_dev=1 char_dev=0 reg=0 dir=0\nstatus_agree=1\nmissing=0 missing_ec=1\nd=0 d_ec=0\n' md5=9dd61ec38619
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=9dd61ec38619（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。
