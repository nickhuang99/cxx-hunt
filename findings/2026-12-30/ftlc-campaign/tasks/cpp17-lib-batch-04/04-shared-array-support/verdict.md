# 04-shared-array-support

## 判定

**支持**

## 为什么引入（why）

P0414R2（cppreference 该行：shared_ptr/weak_ptr 数组支持）给 shared_ptr<T[]> 与 weak_ptr<T[]> 增加数组重载与 operator[] 下标访问，动机是让智能指针管理数组并能像内建数组一样下标。

## 文档（本地 cppreference 镜像）

cppreference: memory/shared_ptr/operator_at.html, memory/shared_ptr.html（CP root: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）

## 实测

case.cpp: shared_ptr<int[]> operator[] 写入、weak_ptr<int[]> 加锁、有界 int[3]、reset(new int[2])；三方 md5 2072d42f7cd10095b3ca44b68a55e405 一致 rv=0。FTM: __cpp_lib_shared_ptr_arrays gcc/clang=201611L，ftlc 未定义（known #701 类；功能支持）。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒。
