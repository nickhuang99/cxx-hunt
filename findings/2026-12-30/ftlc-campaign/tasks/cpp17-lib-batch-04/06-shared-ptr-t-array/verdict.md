# 06-shared-ptr-t-array

## 判定

**支持**

## 为什么引入（why）

P0497R0 在 C++17 中给 std::shared_ptr<T[]> / weak_ptr<T[]> 提供数组支持（正确 delete[]、Y(*)[N] 重载、operator[]）；注意 make_shared<T[]> 是 C++20 的 P0674R1，不属本行。

## 文档（本地 cppreference 镜像）

cppreference: memory/shared_ptr.html, memory/shared_ptr/operator_at.html（CP root: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）

## 实测

case.cpp: shared_ptr<int[]> 构造/下标、shared_ptr<E[]> 含 std::string 元素数组析构、有界 shared_ptr<int[3]>（sizeof=16）、unique_ptr<int[]> 转移。三方 md5 577a5364f7abcb3ec22dd5c96ab3220a 一致 rv=0。FTM: __cpp_lib_shared_ptr_arrays gcc/clang=201611L ftlc 未定义（known #701 类）。初版误用 make_shared<T[]>（C++20 P0674R1）三方都拒，已剔除（不属本行）。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒。
