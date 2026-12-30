# P0088R3 — std::variant

## 判定
**支持**

## 为什么引入（[why]）
C++17 需要**值语义的类型安全 union**（无需手写 tag、自动调用/析构替代成员）：`variant<Ts...>` 始终持有某个替代项（或 `valueless_by_exception`），越界/错类型取 `std::get` 抛 `std::bad_variant_access`，`std::visit` 做模式匹配。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/variant.html`。

## 用例（case.cpp）
- `variant<int,string> v = 42` → `index()==0`, `get<int>`；赋值 string → index 1；
- 错类型 `get<int>` 抛 `bad_variant_access`；`get_if<int>` 为 null、`get_if<string>` 非空；
- `holds_alternative<string>`、`valueless_by_exception()==0`；
- `std::visit(Overload{}, v)`（C++17 overloaded-lambda 惯用式）：string → size，int → x*2；
- 比较：`int(1) < string("x")`（index 优先）；
- `variant<monostate,int>` 默认 index 0；`emplace<int>(5)`；
- 移动构造后目标值保留；
- 补充探针 `probe.cpp`（三方一致）：重复类型 `variant<int,int>` 用 `in_place_index<1>` 与 `get<1>`；泛型 lambda `std::visit`；二元 `std::visit(f, v1, v2)` 返回 int。

## 实测（-std=c++17 -O0）
| 编译器 | cc/run | stdout md5 |
|---|---|---|
| gcc 16.2.0 | 0/0 | dcb2ea251f05 |
| clang 23.1.7 | 0/0 | dcb2ea251f05 |
| ftlc 0.5.5 | 0/0 | dcb2ea251f05 |

stdout：`0 42\n1 abc\nbad-variant-access\n1 1\n1 0\n3\n42\n1 1\n0 1\n1 5\nmoved\n`
FTM：`__cpp_lib_variant` 三方 202102L。
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- 复现：`python3 ../run_batch.py <feature-id>`（逐命令见 cmd.txt）
