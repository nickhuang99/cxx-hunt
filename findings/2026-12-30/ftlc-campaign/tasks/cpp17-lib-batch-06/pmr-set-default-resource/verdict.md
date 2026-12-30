# std::pmr::set_default_resource (C++17) — 三方实测（C++17）

## 判定
**支持**

## 为什么引入（[why]）
设置默认资源（非空则用之，空则恢复 `new_delete_resource()`），返回旧值；与 `get_default_resource` 同步。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/set_default_resource.html`

## 用例
- `case.cpp`（md5 `9cf25f48e91a` 三方一致）：连续两次 `set_default_resource` 的旧值链（old→c1→c2）、**默认构造的 `pmr::vector` 分配落到 c2 而非 c1**（`used_c2=1 used_c1=0`，证明设置真的改变行为）、`nullptr` 恢复并返回 c2。

## 环境与复现
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- stdout 全文见 `result.txt`，逐命令见 `cmd.txt`；复现：`python3 ../run_batch.py <feature-id>`

