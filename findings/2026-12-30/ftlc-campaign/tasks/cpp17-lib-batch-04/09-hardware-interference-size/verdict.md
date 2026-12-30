# 09-hardware-interference-size

## 判定

**支持**

## 为什么引入（why）

P0154R1 定义 std::hardware_destructive_interference_size（避免 false sharing 的间距）与 hardware_constructive_interference_size，动机是给并发数据结构提供可移植缓存行尺寸常量。

## 文档（本地 cppreference 镜像）

cppreference: thread/hardware_destructive_interference_size.html（CP root: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）

## 实测

case.cpp: static_assert d>=c, c>=16, d 为 2 的幂（编译期）；运行输出 d=64 c=64 pair=64 maxalign=16（gcc 与 ftlc 一致 md5 d540075bff3d99d952dc3b7a754445df rv=0）。clang 23.1.7 配 /usr/include/c++/11 头时 cc=1（旧 libstdc++ 头无此常量）——加 gcc16 头（-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ...）后 clang cc=0 且输出同 d=64 c=64 pair=64 maxalign=16，属对照头挑选而非 ftlc 差异。FTM: __cpp_lib_hardware_interference_size gcc/ftlc=201703L，clang(/usr/include/c++/11) 未定义。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒。
