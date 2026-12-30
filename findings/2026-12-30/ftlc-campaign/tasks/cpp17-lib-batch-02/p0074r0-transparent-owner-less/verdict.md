# p0074r0-transparent-owner-less — 支持

**判定：支持**

- **规范**：P0074R0；cppreference memory/owner_less_void.html；ISO [util.smartptr.ownerless]。
- **为什么引入**：std::owner_less<shared_ptr<T>> 只接受同一 T，无法在 set/map 里比较 shared_ptr<Base> 与 shared_ptr<Derived> 或 shared_ptr<void>；P0074R0 加 owner_less<void> 特化，带 is_transparent 且可异构比较。
- **用例**：`case.cpp` 穿透性用例（典型用法 + 边界/反例）；`neg1.cpp` 负例。
- **实测**（-std=c++17 -O0）：compile: gcc=0 clang=0 ftlc=0；三方 run_rc=0，输出 md5 一致。
- **负例**：compile: gcc=1 clang=1 ftlc=1
- **FTM**：无独立 FTM 宏（__cpp_lib_transparent_operators=201510L 三方相同）
- **判定：支持**。
