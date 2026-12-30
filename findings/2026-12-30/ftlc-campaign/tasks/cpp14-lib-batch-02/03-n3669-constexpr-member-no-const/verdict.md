# 03-n3669-constexpr-member-no-const — 支持

**feature**：Fixing constexpr member functions without const · **paper**：N3669
- **规范/为什么引入**：N3669（C++14）修正 C++11 中「constexpr 成员函数隐含 const」的规则（[dcl.constexpr]）；结合 N3652 放宽的 constexpr（C++14），非 const 的 constexpr 成员函数可以修改对象。
- **用例**：`case.cpp`：`struct Counter { constexpr int get(){return x;} constexpr int bump(){return ++x;} }`；`static_assert(is_same<decltype(&Counter::get), int(Counter::*)()>)`（成员函数指针类型**不带 const**）、`&Counter::cref` 仍是 `int(Counter::*)() const`；`constexpr int f()` 里调用 `bump()` 编译期得到 3；成员函数指针调用 + 运行期 bump。
- **三方实测**：gcc/clang/ftlc 全 cc=0, run=0，md5 `a823a04a5e8c053ea90eb2c4f433f1ef`（`f=3 via_ptr=1 bump=2 c.x=2|cc.cref=1`）一致 → **支持**。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`。
