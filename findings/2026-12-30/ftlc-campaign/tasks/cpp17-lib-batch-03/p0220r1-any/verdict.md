# P0220R1 / P0032R3 — std::any

## 判定
**支持**

## 为什么引入（[why]）
C++17 需要一个**类型擦除**的通用值容器，能持有任意可拷贝构造类型的单个值并在取出时做类型检查（P0032R3 完善了 `in_place_type` 构造与 `emplace`）。取错类型抛 `std::bad_any_cast`，指针形式返回 `nullptr`。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/any.html`。

## 用例（case.cpp）
- `any a = 42` → `any_cast<int>`、`type()==typeid(int)`；
- 改为 `std::string`，`type()` 与值；
- 错类型 `any_cast<int>(a)` 抛 `bad_any_cast`；指针形式 `any_cast<string>(&a)` 非空、`any_cast<int>(&a)` 为 `nullptr`；
- 空 any：`has_value()==0`，`type()==typeid(void)`，`any_cast<int>(empty)` 抛；
- 拷贝保留类型与值；`reset()` 清空；
- `any(in_place_type<double>, 7.5)`；`swap` 交换类型；
- 移动后源失效语义（只对目标取值）；`emplace<int>(5)`；
- 补充探针 `probe.cpp`（三方一致）：大对象（132B）引用 `any_cast<Big&>` 修改、`const any&` 的 `const Big&` 取回、赋值拷贝；`any` 不接受 move-only 的 `unique_ptr`（`std::any` 要求可拷贝构造；三方都编译失败，符合标准）。

## 实测（-std=c++17 -O0）
| 编译器 | cc/run | stdout md5 |
|---|---|---|
| gcc 16.2.0 | 0/0 | df21dcfbee3f |
| clang 23.1.7 | 0/0 | df21dcfbee3f |
| ftlc 0.5.5 | 0/0 | df21dcfbee3f |

stdout：`42 1\n1\n1 3\nbad-any-cast\n1 1\nabc\n0 1\n1\n0 1 abc\n7.5\n1 1\n1 moved-string\n5\n`
FTM：`__cpp_lib_any` 三方 201606L。
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- 复现：`python3 ../run_batch.py <feature-id>`（逐命令见 cmd.txt）
