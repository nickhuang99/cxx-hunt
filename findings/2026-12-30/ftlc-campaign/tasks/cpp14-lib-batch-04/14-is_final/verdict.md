# 14-is_final — 支持

**feature**：std::is_final · **paper**：LWG 2112 · **std**：C++14（[meta.unary.prop]）· **page**：types/is final
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_final.html`；LWG2112 提供 is_final，允许泛型库检测 final 类（如 optional：不能继承 final 类，需专门策略）。
- **用例**：`case.cpp`：普通/派生/final/union/final union/模板 final/引用/指针/cv-final 等 11 项检测。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `1fcb51cf344bd851f63c70c383ac2f4e` 三方一致 → **支持**。
- **探针**：`neg_derive_final.cpp`（继承 final 类）三方 cc=1 都拒。
- **备注**：FTM `__cpp_lib_is_final` 201402L 三方一致。cpp14-lib-batch-02 的 lwg2112-is_final 亦 支持（不完整类有 gcc 差异，已记）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。
