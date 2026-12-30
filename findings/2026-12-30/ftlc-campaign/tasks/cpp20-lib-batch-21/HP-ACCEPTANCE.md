# HP 验收 · cpp20-lib-batch-21（task 01a2c644-66df-7ad4-a3b0-7220b3923d5f，C++20 concepts 20 成员）

- 20 成员：17 支持 + 3 DIFF → **3 条新 issue #1570 / #1571 / #1572**
- HP 亲测（-std=c++20 -O0，0.5.5 / 0.5.6 / gcc 16.2 / clang 23.1.7 四家一致复现）：
  - **#1570**（godbolt dasx3a6Ya）：`std::swappable<TD>`（析构 noexcept(false)）ftlc=1、gcc/clang=0；同 ftlc 内 destructible<TD>=false 自相矛盾
  - **#1571**（rM3Ycn96d）：explicit 拷贝构造类型 `is_convertible_v<E&,E>` 与 `copy_constructible<E>` ftlc=1/1、gcc/clang=0/0
  - **#1572**（oMzzbs9oE）：`assignable_from<VA&,VA>` ftlc=1 而 `is_assignable_v<VA&,VA>`=0（同 ftlc false/true 矛盾）、gcc/clang=0/0；VA 只有 operator=(const volatile VA&)
- 查重：swappable noexcept destructor→1（#1564 不同 trait 相邻）、std::swappable→8 无关、is_convertible explicit→0、copy_constructible explicit→2 无关、assignable_from→0、is_assignable concept→0
- 结论：worker 交付真实；3 条新 issue 正文含 godbolt 短链 + Dedup 段。
