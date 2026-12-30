# 11-destroying_delete — std::destroying_delete_t / std::destroying_delete

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/new/destroying_delete_t.html`（`struct destroying_delete_t { explicit destroying_delete_t()=default; }; inline constexpr destroying_delete_t destroying_delete{};` since C++20）；规范：ISO C++20 [new.delete.destroying]；提案 P0722R3
- **为什么引入**：给类自定义 `operator delete(T*, std::destroying_delete_t)` 的标签：类想自己决定析构时机与方式（带前置/后置头分配、按字段选不同 delete 路径）时，`delete p` 先调该 `operator delete` 而不自动调析构——由它自己 `p->~T()` 再 `::operator delete`；解决「析构后不知道实际分配大小」的旧痛点。
- **用例**（`case.cpp`）：`S` 有成员 `operator delete(S*, destroying_delete_t)`（内调 `p->~S(); ::operator delete(p);`）且继承 `Base`（`Base` 亦有 destroying delete）；`delete s` 输出 `dd dtor`、`dtor_calls=1`、`dd_calls=1`；`delete (Base*)new S(5)` 走基类 destroying delete 输出 `dd dtor base_dtor`。
- **实测**：case.cpp 三方 cc=0 run=0 md5 cedae2a49c704d8c9abfbc3e891beb23 一致（`dd dtor base_dtor calls=1,1|dd dtor base_dtor done|`）。
- **备注**：`decltype(std::destroying_delete)` 是 `const destroying_delete_t`（`inline constexpr`），用 `remove_cv_t` 断言；`static_assert(std::is_same_v<std::remove_cv_t<decltype(std::destroying_delete)>, std::destroying_delete_t>)`。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
