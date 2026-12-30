# 08-p3136r1-algorithm-function-objects — 判定: 支持

**特性**：P3136R1 (DR20) Algorithm function objects
**为什么引入**：std::ranges 算法的函数对象（CPO）形式正式化：算法名是 customization point object（如 ranges::find/sort 是对象，不是函数模板重载集），ADL 屏蔽。
**规范 / 文档**：cppreference local: en/cpp/algorithm/find.html（algorithm function object 标注）；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/alg.func.obj.html。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`std::ranges::sort(v)`、`std::ranges::find(v,1)` 取迭代器差、`is_class_v<decltype(std::ranges::find/sort)>`、`is_object_v`。**三方 cc=0 输出 `2 0 1 1 1` 同 md5 18f95568e76ac1dc1561db877703497a**（clangctl 同）。
- **min/min.cpp**：`is_class_v<remove_cvref_t<decltype(std::find)>>`（P3136R1 也让 std 算法是函数对象）→ 三方都 cc=1（gcc: `'decltype' cannot resolve address of overloaded function`; clang 同；ftlc: `static assertion failed`）→ 三方都认为 std::find 不是单一对象（libstdc++16 的 std::find 仍是重载函数模板），不算 ftlc DIFF。
- **判定依据**：三方一致 → 支持。

**判定：支持**
