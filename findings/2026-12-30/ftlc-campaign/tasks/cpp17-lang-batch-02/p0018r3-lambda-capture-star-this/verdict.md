# p0018r3-lambda-capture-star-this — 支持

**判定：支持**

- **规范**：P0018R3（Lambda capture of `*this`）；cppreference `language/lambda.html`。
- **为什么引入**：`[this]` 捕获的是裸指针，对象析构后 lambda 悬垂；C++17 允许 `[*this]` 按值拷贝整个对象，lambda 生命周期可超出原对象。
- **用例**：`case.cpp` 中 `X::by_value()` 返回 `[*this]{...}`、`by_this()` 返回 `[this]{...}`、`mut_copy()` 返回 mutable `[*this]`；在修改 `x.v` 后检查按值拷贝停在旧值 42、按指针看到新值 99，mutable 副本自增两次得 43,44，并验证 lambda 在 `make()` 返回后（原对象已亡）仍打印 7。
- **实测**（-std=c++17 -O0）：case.cpp 三方 cc=0，run rc=0，输出逐字节相同（md5 95b7d57b28e891f653da20acc687394c，`value=42 this=99 / mut=43,44 / outlives=7`）。附加 `edge/i6_this_const.cpp`（const 成员函数中 `[*this]`）三方输出 1 相同。
- **FTM**：`__cpp_lambdas` ftlc=200907L 与 gcc/clang 相同（P0018R3 无独立 FTM 宏）。
- **判定：支持**。
