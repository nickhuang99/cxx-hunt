# std::destroy_at (C++17) — 三方实测（C++17）

## 判定
**支持**

## 为什么引入（[why]）
同 P0040R3 族：显式调用对象所在位置的析构函数（无需写 `p->~T()`）。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/destroy_at.html`

## 用例
- `case.cpp`（md5 `d8a6b68f1d46` 三方一致）：析构 `A(5)` → 原地复用再构造 `A(6)`（`b=6`）→ 析构，输出顺序三方一致；对平凡 `int` 调 `destroy_at` 合法（`trivial-ok`）。

## 环境与复现
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- stdout 全文见 `result.txt`，逐命令见 `cmd.txt`；复现：`python3 ../run_batch.py <feature-id>`

