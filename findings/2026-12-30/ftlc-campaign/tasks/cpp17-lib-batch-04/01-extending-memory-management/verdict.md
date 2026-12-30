# 01-extending-memory-management

## 判定

**支持**

## 为什么引入（why）

P0040R3 给 <memory> 补全 C++17 的对象生命周期原语：destroy_at/destroy/destroy_n 与 uninitialized_move(_n)/uninitialized_default_construct(_n)/uninitialized_value_construct(_n)，动机是让库代码能在原始存储上正确 begin/end 对象生命周期（[obj.lifetime]/[specialized.destroy]/[specialized.construct]）。

## 文档（本地 cppreference 镜像）

cppreference: memory/destroy_at.html, memory/destroy_n.html, memory/uninitialized_move_n.html, memory/uninitialized_default_construct_n.html, memory/uninitialized_value_construct_n.html（CP root: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）

## 实测

case.cpp: ctor/dtor 计数 + default/value/move 三组 + destroy_at/destroy_n，三方输出逐字节一致 md5 439c628331259ec235d7edd713e5e405 (gcc=clang=ftlc)。FTM: __cpp_lib_raw_memory_algorithms gcc/clang=201606L，ftlc 未定义（属 known #701 类，不报新 issue；功能实测齐全）。注意：uninitialized_move_n 返回 pair<T*,T*>，用例用 re.first == r+2 判等。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒。
