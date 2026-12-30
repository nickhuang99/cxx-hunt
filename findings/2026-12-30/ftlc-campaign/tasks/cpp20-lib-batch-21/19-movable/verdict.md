# 19-movable — std::movable — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::movable`（C++20，P0898R3 Concepts library）
- **page**：cppreference `cpp/concepts/movable`；规范：ISO C++20 [concept.movable]（/mnt/sda3/diabloforum/cxx-2026-12-02/concept.movable.html；cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/cpp/concepts/movable.html）
- **为什么引入**：move_constructible && assignable_from<T&,T> && swappable。
- **用例**（`case.cpp`）：std::movable 的约束模板典型用法 + 全类型矩阵逐条打印 concept/type-trait 布尔位（含 cv/ref/数组/函数/void/自定义类型的边界与反例，矩阵内嵌）；`neg.cpp` 独立最小反例，三方均须拒绝（已实测三方 cc=1）。
- **实测**：case.cpp 三方 cc=0 run=0，md5 376e86431700d377d4595adbebea0a8f 一致（`use=2,1|mv=11110000001|st=111`）；neg.cpp 三方均拒（cc=1）。
- **依据/备注**：—
- **FTM**：`__cpp_concepts` ftlc 201907L vs gcc/clang 202002L（属 #701 已知 FTM 宏族，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0
