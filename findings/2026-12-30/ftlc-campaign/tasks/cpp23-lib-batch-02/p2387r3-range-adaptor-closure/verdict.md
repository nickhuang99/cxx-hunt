# p2387r3-range-adaptor-closure — Pipe support for user-defined range adaptors + std::bind_back (P2387R3)

**判定：DIFF**

- **规范**：cppreference `ranges/range_adaptor_closure.html`（本地镜像缺该页；见 `ranges/views.html` 与 ISO 提案 P2387R3）；ISO 草案 [range.adaptor.closure] / [func.bind.back]。
- **为什么引入**：允许用户自定义 range adaptor closure 并可用 | 组合，std::bind_back 作为核心构造块。
- **正例**：case.cpp：自定义 add_n : range_adaptor_closure（v | add_n{5} = 21）、closure|closure（b=21）、std::bind_back(std::plus<int>{},10) 套 transform（c=36）、f5=15；三方 cc=0 run_rc=0，功能输出一致。
- **边界/负例**：DIFF 点：`plus_noexcept=1 bindback_noexcept=1`（ftlc）vs `plus_noexcept=0 bindback_noexcept=0`（gcc=clang）。根因：ftlc 内嵌 prelude 的 std::plus<T>/less<T>/equal_to<T>/minus<T> operator() 无 noexcept 说明符（`src/rt/prelude/utility.hpp:210`，嵌入副本 `build/gen/runtime_embed.cpp:27694`），但 `noexcept(std::plus<int>{}(1,2))` 在 ftlc 求值为 **true**；同一 ftlc 对**用户**模板 functor（`template<class T> struct myplus`）求值为 0（正确），只对 prelude 的这批 functor 错成 1（repro_noexcept_plus.cpp / repro_noexcept_shows_plus_int.cpp / repro_noexcept_plain_struct.cpp）。ISO [expr.unary.noexcept]：无 noexcept 说明符的函数非 noexcept；std::plus<int> 在标准里亦无 noexcept → gcc/clang 给 0 是对的。
- **FTM**：`__cpp_lib_bind_back` = 202202L 三方一致。
- **结论**：DIFF — 功能输出三方一致；noexcept(std::plus<int>{}(1,2)) ftlc=1 vs gcc/clang=0 → DIFF，见 issue-draft.md。
