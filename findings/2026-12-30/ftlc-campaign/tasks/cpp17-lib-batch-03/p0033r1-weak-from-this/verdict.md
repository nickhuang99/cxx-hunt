# P0033R1 — std::enable_shared_from_this::weak_from_this

## 判定
**支持**

## 为什么引入（[why]）
`shared_from_this()` 在对象没有 shared_ptr 所有者时抛 `bad_weak_ptr`；C++17 需要一种**不抛异常的探测**——得到一个指向同一控制块的 `weak_ptr`，未共享拥有时为空。P0033R1 为 `enable_shared_from_this` 增加 `weak_from_this()`（成员 + const 成员）。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/enable_shared_from_this/weak_from_this.html`。

## 用例（case.cpp）
- `make_shared<Node>(7)` 后 `weak_from_this()` 非空、`use_count()==1`、`lock()->v==7`；
- 栈上对象 `Node raw(3)` 的 `weak_from_this().expired()` 为真（无控制块）；
- `p.reset()` 后 weak 过期；
- `shared_from_this()` 与 `weak_from_this()` 共存仍正常；
- 拷贝构造的 Node 的 `weak_from_this()` 为空（copy 不继承控制块）。

## 实测（-std=c++17 -O0）
| 编译器 | cc | run | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 3551fed6ec19 |
| clang 23.1.7 | 0 | 0 | 3551fed6ec19 |
| ftlc 0.5.5 | 0 | 0 | 3551fed6ec19 |

三方 stdout 逐字节一致：
`1 1 7\n1 1\n1\n9 2\n1\n`

## 备注
FTM `__cpp_lib_enable_shared_from_this`（gcc/clang=201603L）在 ftlc 未定义 → known #701 类，不另提。
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- 复现：`python3 ../run_batch.py <feature-id>`（逐命令见 cmd.txt）
