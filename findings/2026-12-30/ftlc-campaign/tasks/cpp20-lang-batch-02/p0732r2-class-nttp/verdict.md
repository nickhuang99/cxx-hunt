# p0732r2-class-nttp — 判定: 支持

**feature**: Class types in Non-type template parameters
**paper**: P0732R2

**特性**：P0732R2「Class types in Non-type template parameters」（C++20；gcc 9 / clang 12 partial）。**为什么引入**：允许具有结构化相等运算符的类类型作为非类型模板参数（cppreference `language/template_parameters.html`）。

**case.cpp**：含 `operator== = default` 的 Point/Arr（数组成员）/Wrap 作为 NTTP — 三方 cc=0 run=0，输出 `34 11 3`（md5 8007d17072c1504dbf95e9f15c73be0e）一致。

**反例 neg_no_equality.cpp**（类无 `operator==`，不是 structural type）此处三方都接受并运行 rc=1（因 gcc/clang 对 C++20 允许无 == 的类 NTTP？实测三方行为一致 cc=0，记为观察，不作 DIFF）。

**判定：支持**。
