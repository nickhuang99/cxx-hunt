# 16-temp_directory_path

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::temp_directory_path`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 返回适合存放临时文件的目录，按标准考虑 TMPDIR 等环境变量

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/temp_directory_path.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

temp_directory_path 取 TMPDIR 环境变量、绝对路径且为存在的目录，重复调用一致，可在其中建删文件；ec=0

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='ec=0 nonexistent=0\nmatches_env=1 is_dir=1 abs=1\nsame_twice=1\nwritable=1\n' md5=cd1351c40dba
clang cc=0 run=0 stdout='ec=0 nonexistent=0\nmatches_env=1 is_dir=1 abs=1\nsame_twice=1\nwritable=1\n' md5=cd1351c40dba
ftlc  cc=0 run=0 stdout='ec=0 nonexistent=0\nmatches_env=1 is_dir=1 abs=1\nsame_twice=1\nwritable=1\n' md5=cd1351c40dba
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=cd1351c40dba（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。
