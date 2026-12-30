# 10-read_symlink

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::read_symlink`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 读 POSIX readlink 的链接内容，不解析目标是否存在

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/read_symlink.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

read_symlink 读回相对、绝对、带子目录的目标原文；对非符号链接与缺失路径返回空 path 且置 ec；抛重载生效

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='rel=t\nabs=/nowhere/abs_target\nnested=sub/rel ec=0\nnot_sym=1 empty=1\nmissing_empty=1 ec_ok=1\nthrew=1\n' md5=7ecba9defff5
clang cc=0 run=0 stdout='rel=t\nabs=/nowhere/abs_target\nnested=sub/rel ec=0\nnot_sym=1 empty=1\nmissing_empty=1 ec_ok=1\nthrew=1\n' md5=7ecba9defff5
ftlc  cc=0 run=0 stdout='rel=t\nabs=/nowhere/abs_target\nnested=sub/rel ec=0\nnot_sym=1 empty=1\nmissing_empty=1 ec_ok=1\nthrew=1\n' md5=7ecba9defff5
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=7ecba9defff5（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。

## 补充探针（证据 probes/p_readlink_slash.cpp）

read_symlink("ds/") 带尾斜杠：gcc 空 path ec=0、ftlc 空 path ec=0、clang 空 path ec=22。gcc!=clang，不是 ftlc DIFF；ISO 未规定尾斜杠错误码 → 仅记录不报。
