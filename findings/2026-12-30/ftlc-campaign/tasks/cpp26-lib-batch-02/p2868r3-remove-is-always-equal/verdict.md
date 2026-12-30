# p2868r3-remove-is-always-equal — Removing deprecated typedef std::allocator::is_always_equal

**判定：DIFF**

- **规范**：P2868R3；P2868R3 移除已弃用的 std::allocator<T>::is_always_equal（C++23 弃用，C++26 移除；allocator_traits::is_always_equal 保留）。
- **文档**：cppreference memory/allocator.html（is_always_equal (deprecated C++23) (removed C++26)）；ISO [allocator.members]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=False；详见 result.txt 与 cmd.txt
- **依据/备注**：gcc=clang: has_iae<std::allocator<int>> == 0（已移除），allocator_traits::is_always_equal == 1；ftlc: has_iae == 1（std::allocator<int>::is_always_equal 在 -std=c++26 下仍存在）→ DIFF，issue-draft.md

