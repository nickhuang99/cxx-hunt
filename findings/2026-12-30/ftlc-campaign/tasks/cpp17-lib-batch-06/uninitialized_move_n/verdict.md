# std::uninitialized_move_n (C++17) — 三方实测（C++17）

## 判定
**支持**

## 为什么引入（[why]）
同 P0040R3 族：带计数的版本，返回 `pair<InputIt, ForwardIt>`。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/uninitialized_move_n.html`

## 用例
- `case.cpp`（md5 `b43b45edcdbb` 三方一致）：move-only `Box`（拷贝构造 `= delete`）3 个移动成功 → 证明走的是 move 而非 copy；返回值 `first-src=3`、`second-dst=3`；`count=0` 时两指针原地返回（`zero_in=0 zero_out=0`）。

## 环境与复现
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- stdout 全文见 `result.txt`，逐命令见 `cmd.txt`；复现：`python3 ../run_batch.py <feature-id>`

