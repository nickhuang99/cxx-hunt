# std::uninitialized_value_construct (C++17) — 三方实测（C++17）

## 判定
**支持**

## 为什么引入（[why]）
同 P0040R3 族：value-initialization，平凡类成员被零初始化（与 default-init 的关键差异）。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/uninitialized_value_construct.html`

## 用例
- `case.cpp`（md5 `570a125c6412` 三方一致）：`struct D{int x;}` 三个对象全部零初始化（`0 0 0`）、带用户构造 `User` 调 ctor（`u.v=9`）、先放 123 再 destroy 再 value_construct 得 `after-value-init=0`（证明零初始化确实发生）。

## 环境与复现
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- stdout 全文见 `result.txt`，逐命令见 `cmd.txt`；复现：`python3 ../run_batch.py <feature-id>`

