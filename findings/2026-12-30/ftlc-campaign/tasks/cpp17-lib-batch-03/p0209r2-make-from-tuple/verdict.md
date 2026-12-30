# P0209R2 — std::make_from_tuple

## 判定
**支持**

## 为什么引入（[why]）
C++17 前把 tuple 元素解包去构造 T 必须手写 `std::apply` + 聚合/构造函数技巧；P0209R2 提供 `make_from_tuple<T>(t)`，语义等价于用 `get<I>(t)...` 调用 T 的构造函数（转发引用），与 `std::apply` 互补。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/make_from_tuple.html`。

## 用例（case.cpp）
- `make_from_tuple<Point>(tuple<int,int>(3,4))` → 调用 Point(int,int)（输出 `Point(3,4)` / `3 4`）；
- `make_from_tuple<Point>(make_tuple(5,6))`；
- 三参类型 `Three(int,string,double)`；
- `std::pair<int,int>` 也是 tuple-like → Point(7,8)；
- 空 tuple → 默认构造 `D()`；
- 补充探针（三方一致）：`std::array<int,2>`（tuple-like `std::get<N>`）与 `std::tie` / `forward_as_tuple` 的引用元素；显式构造 `explicit V(double)`。

## 实测（-std=c++17 -O0）
| 编译器 | cc/run | stdout md5 |
|---|---|---|
| gcc 16.2.0 | 0/0 | 7b712e65b15d |
| clang 23.1.7 | 0/0 | 7b712e65b15d |
| ftlc 0.5.5 | 0/0 | 7b712e65b15d |

stdout：`Point(3,4)\n3 4\nPoint(5,6)\n5 6\n1 hi 2.5\nPoint(7,8)\n7 8\nD()\n9\n`
FTM：`__cpp_lib_make_from_tuple` 三方 201606L。
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- 复现：`python3 ../run_batch.py <feature-id>`（逐命令见 cmd.txt）
