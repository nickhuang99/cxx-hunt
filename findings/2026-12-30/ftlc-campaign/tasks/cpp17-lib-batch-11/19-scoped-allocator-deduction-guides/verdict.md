# 19-scoped-allocator-deduction-guides — 支持（ftlc 符合标准；gcc/clang 的 libstdc++ 缺 guide）

**Feature**: std::scoped_allocator_adaptor deduction guide (CTAD)
**Paper**: P0433R2 (Integrating template deduction for class templates into the standard library)

## 为什么引入（why）
引入动机：[allocator.adaptor.syn] 提供 `scoped_allocator_adaptor(OuterAlloc, InnerAllocs...) -> scoped_allocator_adaptor<OuterAlloc, InnerAllocs...>`，让 multilevel 容器的外层分配器可被推导。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/scoped_allocator_adaptor/deduction_guides.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/allocator.adaptor.syn.html（末尾 guide 声明）

## 穿透性用例
case.cpp：CTAD 外一内零 / 外一内二（含 static_assert 推导类型）、显式类型实例与 vector<int, SA> 使用；probe_scoped_vector_string.cpp：vector<string, scoped_allocator_adaptor<allocator<string>>> push_back。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
case.cpp（CTAD）: gcc 16.2.0 cc=1 / clang 23.1.7 cc=1 / ftlc 0.5.5 cc=0 run=0 输出 `ok 1 1 2 outer_eq=1 inner_eq=1`（md5 3b54037be243）→ DIFF（ftlc 接受而 gcc/clang 拒，但方向是 **gcc/clang 缺 guide，ftlc 符合标准**；gcc16 的 scoped_allocator 头无任何 deduction guide，grep 0 命中，是 libstdc++ 已知缺失，非 ftlc 缺陷）。

probe_scoped_vector_string.cpp（附带发现，真 ftlc 缺陷）: gcc=clang cc=0，ftlc cc=1 `no matching function for call to '__ftl_range_assign(std::string, std::string, const std::scoped_allocator_adaptor<std::allocator<std::string>>)'` → 与 known **#1390**（same family: scoped_allocator_adaptor + string uses-allocator path）同根因，不重复报新 issue、不另立 DIFF 判定。

**Verdict: 支持** — ftlc 实现符合 [allocator.adaptor.syn]，参考库（gcc 16.2.0 / clang 23.1.7 所带 libstdc++）缺该 deduction guide 属**参考实现缺陷**（同 batch-04 09 的 clang-strictness 先例，不记 ftlc DIFF）；顺带发现的 ftlc 拒绝 vector<string, scoped_allocator_adaptor<allocator<string>>> 归 known #1390，不报新 issue。
