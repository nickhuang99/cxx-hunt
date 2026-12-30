# 01-exchange-n3668 — 支持（主用例三方一致）/ DIFF（探针 = known #1304）

**feature**：std::exchange · **paper**：N3668（C++14）
- **规范/为什么引入**：/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/exchange.html；N3668 在 C++14 引入 `std::exchange(obj, new_value)`：把 `new_value` move-assign 给 `obj` 并返回 `obj` 的旧值（即「取旧置新」的一行写法，用于 move 语义、状态重置）。

**用例 case.cpp**：7 组穿透用例：int（old=5 new=10）、嵌套 `std::exchange(a, std::exchange(b,3))` 链、聚合 struct 交换、vector 元素、`unique_ptr` 置空（旧指针交回、源变 null）、F(int) 转换赋值、自交换。输出 `old=5 new=10|a=2 b=3 r=1|s=7,8 os=1,2|ov=2 v1=9|old=42 newnull=1|f=2 of=1|oy=7 y=7`。

**三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `2885eee9a19e4def507dcb15e401477a` 三方一致 → 主用例 **支持**。

**探针（均 DIFF，但都已报 → known #1304，不新报）**：
- `min/min_exchange_const.cpp`：`std::exchange(const int&, 9)` — gcc=clang cc=1（assignment of read-only reference / cannot assign to const），ftlc cc=0，跑出 `r=5 a=5`（const 变量未变）。
- `min/min_exchange_constexpr.cpp`：在 C++14 用 `std::exchange` 做常量表达式 — gcc=clang cc=1（non-constant / constexpr function never produces a constant expression），ftlc cc=0。（C++20 起才 constexpr，P0202R3）
- 同批 batch-02 已由 HP 确认并提 **issue #1304**（HP-ACCEPTANCE.md 记 godbolt https://godbolt.org/z/asKzY1sYs）。本批此处只复核、不重复起草。
- 另记：`noexcept(std::exchange(x,5))` gcc=1, clang=0, ftlc=1（gcc≠clang，不算 ftlc DIFF）。

**FTM**：`__cpp_lib_exchange_function` = 201304L，三方一致（ftlc `-dM -E` 有定义）→ 非 #701。
**环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1（沙盒 /tmp/ftlc-b03-1634ge）。
