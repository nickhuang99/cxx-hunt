# 06-p2997r1-indirectly-invocable — 判定: 支持

**特性**：P2997R1 (DR20) Removing the common reference requirement from the indirectly invocable concepts（C++26）
**为什么引入**：indirectly_unary_invocable / indirectly_regular_unary_invocable 不再要求 `F&` 对 `iter_common_reference_t<I>` 可调用（与 P2609R3 配套，indirect-value-t<I>+iter_reference_t<I> 两项即可）。
**规范 / 文档**：cppreference local: en/cpp/iterator/indirectly_unary_invocable.html（DR 表 P2997R1）；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/indirectcallable.indirectinvocable.html。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`T`/`Pr`(可转 T)/`It`(value_type=T, operator* -> Pr)/`F`(X( T& ) / Y( Pr )), `std::indirectly_unary_invocable<F,It>` → **gcc cc=0 输出 `readable=1 inv_val=1 inv_ref=1 common_ref=0 unary_F=0 unary_G=1`（md5 c2cc6ec6df4d25053a434080231e9e23）；ftlc 同输出同 md5**；clangctl(gcc16 headers) 同。clang23+/usr/include/c++/11 输出 `unary_F=0 unary_G=0`（= 旧 header 的 libstdc++11 未含 DR20 P2997R1/P2609R3 语义，header 版本差，非 ftlc 差异；且 gcc=ftlc 一致）。
- **min/min.cpp** 静态断言（用 P2997R1 语义的 `indirectly_unary_invocable<F,It>`）三方都 cc=1：gcc/clang/ftlc 均 `static assertion failed`（因为 F 对 iter_value_t<T&>/同 类型结果 X 与 Y 无 common_reference，P2997R1 只是去掉 iter_common_reference_t 那项，不删 common_reference_with<invoke_result)>；两者一致）。
- **判定依据**：gcc=ftlc 一致（clang 旧 header 不算）→ 支持。

**判定：支持**
