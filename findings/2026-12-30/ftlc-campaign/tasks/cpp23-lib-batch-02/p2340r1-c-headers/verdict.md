# p2340r1-c-headers — Clarifying the status of the "C headers" (P2340R1)

**判定：DIFF**

- **规范**：cppreference `header.html` 表 / `cpp/header/cstdint.html`；P2340R1。
- **为什么引入**：明确 <c...> 头把名字放进 std::（可同时留在全局）、<...h> 头放进全局，消除 C 头与 C++ 头混用的歧义。
- **正例**：case.cpp：<cstdint> 等 <c...> 头 + <stdint.h>/<string.h> 全局头混用，std::isalpha/std::strlen/::strlen/std::abs/std::atoi、std::int32_t 与全局 int32_t、C 宏 INT32_C/UINT64_MAX 非限定使用；三方 cc=0 run_rc=0 md5 2841ca9ac58bac1ef3ce1b953ed0ce2b 一致（'alpha=1 len=5 len2=5 i32=7 g32=3 ubig=1 sz=8 abs=3 atoi=41'）。
- **边界/负例**：neg_std_macro_qualified.cpp：`std::UINT64_MAX`/`std::INT32_MAX` 宏名加 std:: 限定 → gcc 16.2 error: expected unqualified-id before '(' token，clang 23.1.7 error: expected unqualified-id（cc=1）；**ftlc cc=0 且 rc=0 运行通过**。宏不是名字，不能被 std:: 限定（[cpp.replace]）；P2340R1 只谈名字（types/functions），不提宏。
- **FTM**：FTM 探针：ftlc/gcc/clang 都没定义 __cpp_lib C-header 相关宏。
- **结论**：DIFF — 正例三方一致；ftlc 接受 std:: 限定的 C 宏（gcc/clang 拒）→ DIFF，见 issue-draft.md。
