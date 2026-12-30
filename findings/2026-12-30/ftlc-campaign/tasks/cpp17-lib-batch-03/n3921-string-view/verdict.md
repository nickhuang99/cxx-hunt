# N3921 / P0220R1 / P0254R2 / P0403R1 — std::string_view

## 判定
**支持**

## 为什么引入（[why]）
C++17 之前「字符串参数」要么 `const std::string&`（隐式分配拷贝）要么 `const char*`（丢长度）；`string_view` 是**非拥有、连续**的字符视图（指针+长度），提供 `remove_prefix/suffix`、`find*`、`substr`、比较等只读操作，并支持 constexpr。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string_view.html`。

## 用例（case.cpp）
- 由 `std::string` 构造，`remove_prefix(6)`/`remove_suffix(1)` → "worl" size 4；
- `find` 命中/ `npos`（`18446744073709551615`）、`substr`、`front/back`；
- 与字面量/其他 view 的 `< == compare`；
- `constexpr string_view cv = "abcdef"` 与 `static_assert(cv.substr(2,3)=="cde")`（constexpr 成员）；
- 空 view：`empty()==1`，`find` 返回 npos；
- 指向 `std::string` 的 view 在源串被改写后反映新值（`Xyz`）；
- `find_first_of("-")`。
补充探针（已单独跑过，三方一致）：`std::literals::string_view_literals` 的 `"hello"sv` UDL 与 constexpr 比较、`std::hash<string_view>`、`std::swap`、多字节 UTF-8 的 `size()==2`。

## 实测（-std=c++17 -O0）
| 编译器 | cc/run | stdout md5 |
|---|---|---|
| gcc 16.2.0 | 0/0 | 7d9faff3c578 |
| clang 23.1.7 | 0/0 | 7d9faff3c578 |
| ftlc 0.5.5 | 0/0 | 7d9faff3c578 |

stdout：
`11\nworl 4\n2 18446744073709551615\n2\n1 1 -1\na f\n1 0 1\nXyz\n1\n`
FTM：`__cpp_lib_string_view` ftlc=201606L vs gcc/clang=201803L（值旧）→ known #701 类，不另提。
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- 复现：`python3 ../run_batch.py <feature-id>`（逐命令见 cmd.txt）
