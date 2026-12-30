# std::optional (P0220R1) — 三方实测（C++17）

## 判定
**支持**

## 为什么引入（[why]）
C++17 前表达「可有可无的值」要用指针（堆分配/哨兵值）；P0220R1 给出值语义的 `optional<T>`：栈内存储、空状态、`value()` 抛 `bad_optional_access`。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/optional.html`

## 用例
- `case.cpp`（md5 `c7d82b1a3636` 三方一致）：默认空/赋值激活（`val=hello size=5`）、**有值 0 vs 空** 比较（`a==0=1`、`a<b=0`）、空 `value()` 抛 `bad_optional_access`、`value_or(42)`、`emplace(1)`→`emplace(2)` 先析构旧值（`ctor 1 dtor 1 ctor 2 t.id=2 dtor 2`）、空 `reset()` 无副作用、拷贝/移动、`std::in_place` 三参构造 `zzz`、`make_optional`、两个空 `e==e=1 e<e=0`。
- `unsigned long` 转换构造 `optional<long>(3)` 正常。

## 环境与复现
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- stdout 全文见 `result.txt`，逐命令见 `cmd.txt`；复现：`python3 ../run_batch.py <feature-id>`

