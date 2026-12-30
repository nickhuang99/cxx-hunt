# 04-three_way_comparable — three_way_comparable / three_way_comparable_with (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：支持**
- **feature**：three_way_comparable / three_way_comparable_with · **paper**：P0768R1 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/compare/three_way_comparable`
- **为什么引入**：用 concept 约束一个类型是否提供与原语比较语义一致的 <=>（以及跨类型 T,U 的对称比较），供 ranges/算法约束使用。
- **用例** (`case.cpp`)：struct Good(defaulted)/OnlyStrong/Weak/Partial/EqOnly(无<=>)/NoSpaceship/Mixed(带 int 转换以获得 common_reference)；static_assert 与运行期输出一批 concept 真假（Good/Weak/Partial/OnlyStrong=true, EqOnly/NoSpaceship=false, three_way_comparable_with<Mixed,int>=true, <Good,OnlyStrong>=false）；neg_less_only.cpp 输出 0。
- **实测**：三方 cc=0，run_rc=0，md5 a0963c0a3ac90e37fed9b753ff4e8921 一致：`good=1 weak=1 eqonly=0 nosp=0 mixed_int=1 good_only=0|cmp=1 1 1|mixed=111|`。neg_less_only md5 897316929176464ebc9ad085f31e7284 一致（输出 0）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
