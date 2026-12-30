# std::pmr::polymorphic_allocator (C++17) — 三方实测（C++17）

## 判定
**支持**

## 为什么引入（[why]）
C++17 前容器的 allocator 是静态类型，同类容器不同资源不可互换；polymorphic_allocator 让运行时多态资源成为同一静态类型的 Allocator。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/polymorphic_allocator.html`

## 用例
- `case.cpp`（md5 `4e79e7f693fe` 三方一致）：自定义 `CountingResource` 认领分配（`allocs_gt0=1 deallocs_gt0=1`）并独占释放、`pmr::vector` reserve/push、同资源 `==` 为 1 / 异资源为 0、默认构造 `polymorphic_allocator<char>` 的 `resource()==get_default_resource()`、`allocate(4)`/`deallocate`、`pmr::string` 长串（31 字节触发分配）释放时回调 `str_freed=1`。

## 环境与复现
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- stdout 全文见 `result.txt`，逐命令见 `cmd.txt`；复现：`python3 ../run_batch.py <feature-id>`

