# N1913/LWG1192 — Member functions cbegin, cend, crbegin, crend of containers

**判定：支持**

- **规范**：N1913（Container::cbegin/cend）+ LWG1192；C++11 [container.requirements]；cppreference `container.html`、`string/basic_string.html`、`iterator.html`（`std::cbegin/cend` 另在 C++14）。
- **为什么引入**：非 const 容器上 `begin()` 返回 mutable iterator，只读遍历需要 const iterator。N1913 给所有标准容器加 `cbegin/cend/crbegin/crend` 成员，恒返回 const 迭代器。
- **用例**：`case.cpp` —— 对 `std::vector<int>` 用 `static_assert(is_same<decltype(v.cbegin()), const_iterator>)` 与 `crbegin` 类型检查；`vector` 前向/反向遍历、`map` 的 `cbegin/cend`、`string` 的 `cbegin/cend`。
- **实测**（-std=c++11 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run=0，md5 79ac78ee3ed2，三方 `fwd=60 rev=3210 msum=3 str=abc`。
- **判定：支持**。
