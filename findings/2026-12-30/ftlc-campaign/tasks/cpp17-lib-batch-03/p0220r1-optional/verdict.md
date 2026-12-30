# P0220R1 — std::optional

## 判定
**支持**

## 为什么引入（[why]）
C++17 需要一种**值语义的「可能没有值」**类型（替代魔数/指针/`pair<bool,T>`），被析构时不调 T 的析构，未启用时 `value()` 抛 `std::bad_optional_access`，并支持 `value_or`、比较、`in_place` 构造。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/optional.html`。

## 用例（case.cpp）
- 有值/空 `optional<string>`：`has_value`、`operator->`、`value_or("none")`；
- `o = std::nullopt` 清空；`e.value()` 抛 `bad_optional_access`；
- **析构计数**：`optional<S> s; s.emplace(5); s.emplace(6); s.reset(); s.reset();` 输出 `ctor 5 / dtor 5 / ctor 6 / 6 / dtor 6`，证明 emplace 先析构旧值、reset 只析构一次；
- 启用零值 `optional<int>(0)` vs 空：`has_value` 区分；`n > d`（启用 > 未启用）；
- 拷贝/移动 optional；`make_optional<string>("mv")`；`optional<const char*>` → `optional<string>` 转换构造；
- `in_place` 构造 `optional<string>(std::in_place, "ip")`；字面量转换构造；
- 干净用例不涉及 C++23 的 `transform/and_then`（-std=c++17 下无此成员）。
补充探针（三方一致）：`swap`、`hash<optional<int>>`、比较 `o == "x"`（可选 T 与 U 比较）、`optional<long>` 自 `optional<int>` 转换、`bad_optional_access` 继承 `std::exception`、`const optional<int>` 访问。

## 实测（-std=c++17 -O0）
| 编译器 | cc/run | stdout md5 |
|---|---|---|
| gcc 16.2.0 | 0/0 | d8a60050942c |
| clang 23.1.7 | 0/0 | d8a60050942c |
| ftlc 0.5.5 | 0/0 | d8a60050942c |

stdout：
`1 0 2\nhi none\n0\nbad-optional-access\nctor 5\ndtor 5\nctor 6\n6\ndtor 6\n1 0 0\n1\n1\n0\nmv\nlit\nip\nfrom-ptr\n4\n`
FTM：`__cpp_lib_optional` 三方 201606L。
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- 复现：`python3 ../run_batch.py <feature-id>`（逐命令见 cmd.txt）
