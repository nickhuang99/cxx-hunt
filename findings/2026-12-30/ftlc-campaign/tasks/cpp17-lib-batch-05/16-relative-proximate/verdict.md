# 16-relative-proximate

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::relative / proximate`
- paper/DR: P0218R1
- 为什么引入: relative 用 canonical 解析后算相对路径；proximate 当 relative 为空时回退给 p（两者都走文件系统）。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/relative.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.relative.html

## 实测用例（case.cpp）

相对基准相对路径、相同路径=.、上级=..、绝对基准、proximate 的 ../.. 情形、真实文件相对、dot 基准。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='rel=b ec=0\nsame=. ec=0\nup=.. ec=0\nabs_base=y/z ec=0\nprox=../../tmp/q/r ec=0\nprox2=b ec=0\nrel_real=b/c ec=0\ndotbase=a ec=0\n' md5=4d4f20c0eb30
clang cc=0 run=0 stdout='rel=b ec=0\nsame=. ec=0\nup=.. ec=0\nabs_base=y/z ec=0\nprox=../../tmp/q/r ec=0\nprox2=b ec=0\nrel_real=b/c ec=0\ndotbase=a ec=0\n' md5=4d4f20c0eb30
ftlc  cc=0 run=0 stdout='rel=b ec=0\nsame=. ec=0\nup=.. ec=0\nabs_base=y/z ec=0\nprox=../../tmp/q/r ec=0\nprox2=b ec=0\nrel_real=b/c ec=0\ndotbase=a ec=0\n' md5=4d4f20c0eb30
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 4d4f20c0eb30。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
