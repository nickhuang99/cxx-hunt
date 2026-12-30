# std::pmr::memory_resource (C++17) — 三方实测（C++17）

## 判定
**支持**

## 为什么引入（[why]）
P0220R1 的抽象资源接口（`do_allocate`/`do_deallocate`/`do_is_equal`）+ 标准资源：new_delete、null（分配抛 bad_alloc）、monotonic、pool。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/memory_resource.html`

## 用例
- `case.cpp`（md5 `7fd517679113` 三方一致）：自写固定缓冲区 resource 分配成功且 16 字节对齐、`dealloc` 回调、`new_delete_resource()` 非空、**`null_memory_resource()->allocate` 抛 `std::bad_alloc`**、`monotonic_buffer_resource` 承载 `pmr::vector`（`mono_size=2`）、`is_equal` 自反且异对象为 0、`unsynchronized_pool_resource allocate/deallocate`。
- 编译警告三方一致（nodiscard 返回值忽略），仅诊断文本不同（gcc/clang/`ftlc` 各自措辞）。

## 环境与复现
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- stdout 全文见 `result.txt`，逐命令见 `cmd.txt`；复现：`python3 ../run_batch.py <feature-id>`

