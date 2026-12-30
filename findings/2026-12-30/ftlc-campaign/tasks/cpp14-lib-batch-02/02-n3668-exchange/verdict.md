# 02-n3668-exchange — DIFF

**feature**：std::exchange · **paper**：N3668
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/exchange.html` — `template<class T, class U=T> T exchange(T& obj, U&& new_value)` (since C++14, constexpr since C++20)。用一个值替换 `obj` 并返回旧值（move-out + assign 的惯用写法）。
- **用例**：`case.cpp`：int/vector/unique_ptr（move-only）/bool/struct 的 exchange、`std::exchange(q, std::move(p))`、自引用赋值 `exchange(b, b)`、异类型 `exchange(int, long)`；输出 `old_a=5 a=10 ... r=1:one`。
- **三方实测**：gcc/clang/ftlc 全 cc=0, run=0，md5 `6cd7a4830a08641987c59b253eb7160d` 三方一致 → 正向支持；FTM `__cpp_lib_exchange_function=201304L` 三方一致。
- **探针（DIFF 所在）**：
  1. `min/min_exchange_const.cpp`：`const int a=5; std::exchange(a, 9);` — 形参 `T&` 是 **const int**（T 推成 const int），函数体内的 `obj = new_value` 不合法。gcc=clang **cc=1**（`assignment of read-only reference` / `cannot assign to ... const-qualified`），**ftlc cc=0，run=0，输出 `r=5 a=5`**（const 对象「被交换」却没改值）。
  2. `min/min_exchange_constexpr.cpp`：`constexpr int g(int x){ return std::exchange(x, x+1); } static_assert(g(4)==4);` — exchange 在 C++14 **不是 constexpr**（自 C++20 起）；gcc=clang **cc=1**，**ftlc cc=0，run=0 输出 `r=1 a=2 cv=4`**（ftlc 的常量求值器把非 constexpr 的库函数也当常量表达式求值）。
- **判定**：DIFF（gcc=clang 拒、ftlc 收）→ 候选 bug，见 `issue-draft.md`。
- **查重**：见 `dedup-search.txt`（`"exchange const reference"`、`"exchange constexpr"`、`"get_type"` 等搜，无同问题；#1271 是 std::exchange 虚运算符，不同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`。
