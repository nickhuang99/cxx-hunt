# 02-weak-type

## 判定

**支持**

## 为什么引入（why）

P0163R0 给 shared_ptr<T> 加成员类型 weak_type = weak_ptr<T>，动机是让泛型代码能从 shared_ptr 类型直接导出对应 weak_ptr 类型。

## 文档（本地 cppreference 镜像）

cppreference: memory/shared_ptr.html（CP root: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）

## 实测

case.cpp: static_assert weak_type<int>/<const int>/<void>/<int[]>/<S> 与 weak_ptr 相同；weak 构造、use_count、lock()、expired() 三方输出一致 md5 4263162f85e8b386b58d6768ee0adef8。FTM: __cpp_lib_shared_ptr_weak_type gcc/clang=201606L/201606 ftlc 未定义（known #701 类；功能实测支持）。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒。
