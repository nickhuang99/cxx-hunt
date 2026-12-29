# p1847r4-declaration-order-layout — 支持

**判定：支持**

- **规范**：P1847R4（Make declaration order layout mandated）；cppreference `compiler_support/23.html`；ISO 草案 `cxx-2026-12-02/class.mem.general.html`。
- **为什么引入**：C++23 之前，不同访问控制段的非静态数据成员允许重排以省填充，导致 `&s.a < &s.b` 之类依赖声明顺序的代码不可移植、成员指针比较可能反转；C++23 强制所有非静态数据成员按声明顺序布局。
- **用例**：`case.cpp` 定义 `struct S { char a; private: int b; short c; public: double d; char e; }`，在成员函数里报告各成员相对偏移并断言严格递增；另一个全 public 的 `T` 作对照。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_rc=0，三方输出相同（md5 ed64519453479c009c0c81e184cc516a，`a=0 b=4 c=8 d=16 e=24` / `ordered=1 t_ordered=1 sizeof(S)=32`）。
- **说明**：三家在 -std=c++23 下偏移逐一相同（0/4/8/16/24），`sizeof(S)=32` 也相同；无 FTM。
- **判定：支持**。
