# P0258R2 — std::has_unique_object_representations

## 判定
**支持**

## 为什么引入（[why]）
某些底层算法（hash、序列化、memcmp 比较）在类型的对象表示**唯一**（没有 padding、没有多表示值如 ±0/不同 NaN、bool、指针）时可以按字节比较；P0258R2 提供 `std::has_unique_object_representations<T>` 让这类优化可被标准 trait 门控。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/has_unique_object_representations.html`。

## 用例（case.cpp）
- 静态断言：`int/unsigned char/const int/int[3]` true；`float/double/int&` false；`void*` 与 `is_pointer` 一致（由编译器 ABI 定，运行期打印）；
- 运行期打印：bool、int、char、float、double、Empty、S2 (两 int)、Padded (char,int 有 padding)、Float、WithNSDMI、Unscoped/Scoped enum、Arr、string、void、int&、int&&；
- 补充探针（三方一致）：`int F::*`=1、`void()`=0、`const char*`=1、`bool`=1。

## 实测（-std=c++17 -O0）
| 编译器 | cc/run | stdout md5 |
|---|---|---|
| gcc 16.2.0 | 0/0 | 4b17c675d3fb |
| clang 23.1.7 | 0/0 | 4b17c675d3fb |
| ftlc 0.5.5 | 0/0 | 4b17c675d3fb |

stdout：`bool 1\nint 1\nchar 1\nfloat 0\ndouble 0\nEmpty 0\nS2 1\nPadded 0\nFloat 0\nWithNSDMI 1\nUnscoped 1\nScoped 1\nArr 1\nstring 0\nvoid 0\nint& 0\nint&& 0\n`
FTM：`__cpp_lib_has_unique_object_representations` 三方 201606L。
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- 复现：`python3 ../run_batch.py <feature-id>`（逐命令见 cmd.txt）
