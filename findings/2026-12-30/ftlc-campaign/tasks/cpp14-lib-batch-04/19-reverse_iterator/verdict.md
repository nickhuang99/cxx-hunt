# 19-reverse_iterator — 支持（+ DIFF 观察：invalid iterator 构造被接受，known #421 家族）

**feature**：std::reverse_iterator · **std**：C++14（[reverse.iterator]）· **page**：iterator/reverse iterator
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/reverse_iterator.html`；reverse_iterator 把双向/随机访问迭代器包装为逆序迭代器（operator++ 变为 --base），C++14 让其构造/成员 constexpr 更完整。
- **用例**：`case.cpp`：vector 上 reverse_iterator 遍历、distance、operator[]、base()、iterator_traits、std::copy、比较、从 rbegin 构造。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `3d4f8da0c0eea19d8d6f9ac7b0481eb6` 三方一致 → **支持**（正例）。
- **DIFF 探针**：`min_reverse_iterator_not_iter.cpp` / `min_make_reverse_iterator_not_iter.cpp`：`std::reverse_iterator<NotIter>`（NotIter 无 iterator_traits 特化）gcc=clang cc=1（no type named iterator_category），ftlc cc=0（接受）。ftlc 的 `reverse_iterator` 使用 `iter_value_t<It>`/`__ftl_rit_ref`（type_traits.hpp:1081-1100），对非迭代器类型为 void/空但惰性接受 → 属 **#421（Lazy parsing of templates inherently accepts invalid code，open）** 已知家族，不新开 issue。
- **备注**：`reverse_iterator` 本身正例行为（含 operator->/[]）与 gcc/clang 一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。
