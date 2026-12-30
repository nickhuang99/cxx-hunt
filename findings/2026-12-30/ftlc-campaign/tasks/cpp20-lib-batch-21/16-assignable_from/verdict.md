# 16-assignable_from — std::assignable_from — `-std=c++20 -O0`

**判定：DIFF**

- **feature**：`std::assignable_from`（C++20，P0898R3 Concepts library）
- **page**：cppreference `cpp/concepts/assignable_from`；规范：ISO C++20 [concept.assignable]（/mnt/sda3/diabloforum/cxx-2026-12-02/concept.assignable.html；cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/cpp/concepts/assignable_from.html）
- **为什么引入**：左值引用 LHS 可从 RHS 赋值，结果 same_as<LHS>（普通引用语义）。
- **用例**（`case.cpp`）：std::assignable_from 的约束模板典型用法 + 全类型矩阵逐条打印 concept/type-trait 布尔位（含 cv/ref/数组/函数/void/自定义类型的边界与反例，矩阵内嵌）；`neg.cpp` 独立最小反例，三方均须拒绝（已实测三方 cc=1）。
- **实测**：case.cpp 三方 cc=0 run=0，但输出不同：gcc/clang md5 373a55568c3e9dec6d943fabc9973f7d（`use=1,1,10|as=1111001010110010|ref=1|va=00`），ftlc md5 bbb61235f98e683c8b974fec44c70e2e（`use=1,1,10|as=1111001010110010|ref=1|va=10`）。
- **依据/备注**：**DIFF 依据**：ISO C++20 [concept.assignable]：assignable_from<LHS,RHS> = is_lvalue_reference_v<LHS> && common_reference_with<...> && requires(LHS lhs, RHS&& rhs) { { lhs = std::forward<RHS>(rhs) } -> same_as<LHS>; }。struct VA { VA& operator=(const volatile VA&); } → 用右值 VA 赋值不合法（无法把 VA&& 绑到 const volatile VA&）→ is_assignable_v<VA&,VA>=0（三方一致）→ 手写等价的 requires/闭包求值结果 0，而 std::assignable_from<VA&,VA> 在 GCC/Clang 为 0、ftlc 为 1。即 ftlc 对 std::assignable_from 的 concept 求值（ShapeRule::AssignFrom 快路径，src/front/sema_templates.cpp:7737-7741，对类类型直接判 -1 后回退逻辑）与它自身 requires 语义不一致 → 错误接受。（注意 ftlc 的 is_assignable_v 本身正确 0。） 最小复现 `repro_min.cpp`：gcc/clang `va=00（std::assignable_from<VA&,VA>=0, std::is_assignable_v<VA&,VA>=0）`，ftlc `va=10（assignable_from=1, is_assignable=0）`（实测，见 result/issue-draft）。查重关键词 ['assignable_from', 'concept', 'is_assignable', 'volatile', 'ShapeRule', 'requires']；本地 issues dump："assignable_from" 0 条；"volatile" 146 条无概念相关。→ 新 issue 候选 → 新 issue 候选，见 `issue-draft.md`、`dedup-search.txt`。
- **FTM**：`__cpp_concepts` ftlc 201907L vs gcc/clang 202002L（属 #701 已知 FTM 宏族，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0
- **DIFF 附件**：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`（HP 复核后再提 issue）。
