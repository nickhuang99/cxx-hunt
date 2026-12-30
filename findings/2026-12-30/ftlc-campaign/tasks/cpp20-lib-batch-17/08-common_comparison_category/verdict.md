# 08-common_comparison_category — common_comparison_category (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：支持**
- **feature**：common_comparison_category · **paper**：P0768R1 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/compare/common_comparison_category`
- **为什么引入**：取一组比较类别的最强公共类别（strong⊂weak⊂partial），用于多成员聚合的 <=> 返回类型；任一类型非比较类别则为 void。
- **用例** (`case.cpp`)：static_assert 一组：空包->strong、strong+weak=weak、weak+partial=partial、strong+partial=partial、strong+strong=strong、strong+int/weak+void=void；::type 成员；运行期输出；neg_non_category.cpp 断言 <int>=void。
- **实测**：三方 cc=0 run=0 md5 e53168b8b979820f16a2f23b57edf6e7 一致（`t=1 void=1 strong=1|s=1|`）；neg_non_category 三方 md5 d41d8cd9（空）一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
