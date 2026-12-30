# std::pmr::get_default_resource (C++17) — 三方实测（C++17）

## 判定
**支持**

## 为什么引入（[why]）
未显式给资源时 PMR 设施使用的默认资源指针；初始值为 `new_delete_resource()` 的返回值。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/get_default_resource.html`

## 用例
- `case.cpp`（md5 `e163c91cf97b` 三方一致）：初始默认资源 == `new_delete_resource()`、`set_default_resource(&r)` 返回旧值且 `get` 立即生效、默认构造的 `polymorphic_allocator<int>::resource()` 等于新默认资源（**默认资源被真实使用**）、`set_default_resource(nullptr)` 恢复为 new_delete 并返回旧值。

## 环境与复现
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- stdout 全文见 `result.txt`，逐命令见 `cmd.txt`；复现：`python3 ../run_batch.py <feature-id>`

