# std::make_from_tuple (P0209R2) — 三方实测（C++17）

## 判定
**支持**

## 为什么引入（[why]）
P0209R2 补齐 `apply` 的另一半：用 tuple 的每个元素作构造参数直接创建对象（`std::apply` 返回引用不行）。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/make_from_tuple.html`

## 用例
- `case.cpp`（md5 `644d16f9962f` 三方一致）：`tuple<int,int>`/`make_tuple`/`pair`/`array<int,3>` 四种 tuple-like 构造、3 参混合类型（int+string+double）、**空 tuple → 默认构造**、`tie` 传引用（`x=6`）、move-only（`make_tuple(std::string)`）构造成功。
- 注：曾试 `make_from_tuple<std::string>(std::array<char,3>{'a','b','c'})`，三方一致报错（`std::string` 无 3 个 char 的构造），不是编译器差异，已换成 `Arr3(int,int,int)` 聚合 holder。

## 环境与复现
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- stdout 全文见 `result.txt`，逐命令见 `cmd.txt`；复现：`python3 ../run_batch.py <feature-id>`

