# p0811r3-lerp-midpoint — std::lerp() and std::midpoint() (P0811R3)

**判定：DIFF**（正例三方一致；负例探针 ftlc 接受 ill-formed 的 static_assert，dup #410 族，不另开 issue）

- **规范**：cppreference `numeric/midpoint.html`、`numeric/lerp.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/numeric.ops.midpoint.html`（`template<class T> constexpr T midpoint(T a, T b)`，约束 T 为非 cv bool 算术类型或指针；无混合类型 overload）与 `c.math.lerp.html`（`constexpr floating-point-type lerp(floating-point-type, ...)`，[cmath.overload] 给其余算术组合的 additional overload）。
- **为什么引入**：提供不溢出、可 constexpr、单调的线性插值与中点，取代手写 `(a+b)/2` 与 `a+t*(b-a)`。
- **正例**：case.cpp：`midpoint(int,int)` 奇偶进位、`midpoint<long long>` 大数不溢出、指针 midpoint、`lerp` 0/0.25/0.5/1 及 `static_assert` constexpr；三方 cc=0 run_rc=0，stdout md5 77a6ad753680c197d824b04505a69cb5 一致（`m1=3 m2=3 big=9223372036854775805 pidx=5 l0=0.2500 l1=3.0000 l2=2.0 l3=4.0`）。
- **边界/负例（DIFF）**：`neg_midpoint_mixed.cpp`：`static_assert(std::is_same_v<decltype(std::midpoint(1, 2.0)), double>);` — ISO `[numeric.ops.midpoint]` 的 `midpoint(T,T)` 要求同型 T，`midpoint(1, 2.0)` 无匹配 overload；gcc 16.2.0 cc=1 / clang 23.1.7 cc=1，ftlc 0.5.5 cc=0（既不报错也不警告，静态断言被跳过）。这是 ftlc 已公开问题 #410（“Some errors in a static_assert condition are ignored, so a false static_assert can pass”）的同类表现（自家 #1223/#888/#925 同族），非 P0811R3 特有缺陷。见 `dedup-search.txt`。
- **FTM**：`__cpp_lib_interpolate` 三方同为 201902L。
- **结论**：DIFF（duplicate of known #410 family; no new issue）。
