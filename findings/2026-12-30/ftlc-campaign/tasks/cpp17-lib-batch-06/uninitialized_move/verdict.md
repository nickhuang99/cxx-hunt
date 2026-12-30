# std::uninitialized_move (C++17) — 三方实测（C++17）

## 判定
**支持**

## 为什么引入（[why]）
C++17 前批量构造/析构到原始内存要手写 placement new 循环；P0040R3 把 uninitialized_* / destroy* 一族标准化为无异常保证的基础设施（容器/分配器实现用）。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/uninitialized_move.html`

## 用例
- `case.cpp`（md5 `726d7991e599` 三方一致）：3 个带 `std::string` 成员的 `Item` 用 move 构造入原始缓冲区（move 计数 3、返回值 `end-dst=3`）、源 `string` 被移空、`std::destroy` 逐个析构（`~` 顺序 1,2,3）、空区间 no-op。
- 已知 FTM 差异：`__cpp_lib_raw_memory_algorithms` ftlc 未定义（gcc/clang 201606L）属 known #701。

## 环境与复现
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- stdout 全文见 `result.txt`，逐命令见 `cmd.txt`；复现：`python3 ../run_batch.py <feature-id>`

