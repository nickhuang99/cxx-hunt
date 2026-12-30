# p2590r2-start-lifetime-as — 判定: 支持

**特性**：P2590R2「Explicit lifetime management (std::start_lifetime_as, std::start_lifetime_as_array)」+ P2679R2（C++23, DR）
**为什么引入**：提供 `std::start_lifetime_as<T>(void*)` / `start_lifetime_as_array<T>(void*, n)`：在已有存储上隐式创建对象并返回指针，用于 `memcpy`/字节缓冲的反序列化绕开严格别名与 C++20 implicit-lifetime 未定义区。cppreference `memory/start_lifetime_as.html`，[obj.lifetime]，feature_test `__cpp_lib_start_lifetime_as 202207L`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`alignas(T) unsigned char buf[sizeof(T)]; T* p = std::start_lifetime_as<T>(buf); p->a=5; p->b=2.5;` 与 `start_lifetime_as_array<int>(ab,3)` 写 `q[2]=7`；三方 cc=0、run_rc=0、输出 `5 2.5|7` 逐字节相同（md5 2941dc3e1bcae347b646bd503655bfe3）。

FTM 探针：ftlc **未定义** `__cpp_lib_start_lifetime_as`（gcc/clang=202207L）→ 已知 #701。
**判定：支持**（功能三方一致；宏缺失记 #701）。
