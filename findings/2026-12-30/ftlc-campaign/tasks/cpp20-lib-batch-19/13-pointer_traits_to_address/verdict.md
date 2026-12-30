# 13-pointer_traits_to_address — std::pointer_traits<Ptr>::to_address / std::to_address

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/pointer_traits/to_address.html`（`static element_type* to_address(pointer) noexcept;` 可选成员 及 自由函数 `std::to_address` since C++20）；规范：ISO C++20 [pointer.conversion]；提案 P0653R2
- **为什么引入**：`to_address` 是 `pointer_to` 的逆操作：把 fancy pointer 变成裸指针；`std::to_address(p)` 的定制点是 `pointer_traits<Ptr>::to_address(p)`（若有）否则 `p.operator->()`。C++20 起对 `contiguous_iterator` 也生效，是 `ranges` 与分配器互通的关键定制点。
- **用例**（`case.cpp`）：自定义 `Fancy<T>` 特化 `std::pointer_traits`（含 `to_address`）；`std::to_address(Fancy)` 命中 `pointer_traits::to_address`（`ptoa=2`）、仅有 `operator->` 的 `OnlyArrow` 走 `operator->`（`arrow=1`）、裸指针直通、`noexcept(std::to_address(int*))`。
- **实测**：case.cpp 三方 cc=0 run=0 md5 606e9028d0c445fe455d33e29c786b6a 一致（`r=1,1,1,1 ptoa=2 arrow=1|`）。
- **备注**：用例计数 `ptoa=2`/`arrow=1` 证明「先 pointer_traits 再 operator->」的优先级三方一致（`r=1,1,1,1 ptoa=2 arrow=1|`）。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
