# P0298R3 — std::byte

## 判定
**支持**

## 为什么引入（[why]）
C++ 此前用 `unsigned char`/`char` 表达原始字节，但它同时是字符算术类型，容易误参与算术/流操作；P0298R3 引入 `enum class byte : unsigned char`，只允许位运算与比较，强制通过 `std::to_integer` 显式取值（类型安全的内存接口）。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/byte.html`。

## 用例（case.cpp）
- 静态断言：底层类型 `unsigned char`、非算术类型、无 int↔byte 隐式转换、`sizeof==1`、trivially copyable；
- `(b << 4) | byte{0x03}` == 0xf3 (243)；`&=`、`^=`、`>>`；`to_integer`；
- 值初始化数组零填充；`==`、`!=`、`>` 比较。

## 实测（-std=c++17 -O0）
| 编译器 | cc/run | stdout md5 |
|---|---|---|
| gcc 16.2.0 | 0/0 | 854a1b1977ae |
| clang 23.1.7 | 0/0 | 854a1b1977ae |
| ftlc 0.5.5 | 0/0 | 854a1b1977ae |

stdout：`243\n99 49\n1 2 0\n1 1 1\n` 三方一致。
FTM：`__cpp_lib_byte` 三方均 201603L。
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- 复现：`python3 ../run_batch.py <feature-id>`（逐命令见 cmd.txt）
