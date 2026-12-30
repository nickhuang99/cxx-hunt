# std::variant (P0088R3) — 三方实测（C++17）

## 判定
**支持**

## 为什么引入（[why]）
C++17 前需用 `union` + 手工判别标签，析构/异常不安全；P0088R3 给类型安全、异常安全的可判别联合，配 `visit` 与 `std::monostate`。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/variant.html`

## 用例
- `case.cpp`（md5 `5a6418e639f3` 三方一致）：`index()`/`holds_alternative`、`get<int>`/`get<T>` 抛 `bad_variant_access`、`get_if` 空指针/非空、`visit` 单访问器与返回 int、`index` 优先比较（同 index 比值 `x<y=1`；不同 index `n<strvar=1`）、`monostate` 默认 index 0、`in_place_index<1>`、多 variant `visit`（`same_type=0`）。

## 环境与复现
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- stdout 全文见 `result.txt`，逐命令见 `cmd.txt`；复现：`python3 ../run_batch.py <feature-id>`

