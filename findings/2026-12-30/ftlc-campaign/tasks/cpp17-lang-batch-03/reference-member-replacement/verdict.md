# Replacement of class objects containing reference members — P0137R1 — 判定：支持

- feature: `Replacement of class objects containing reference members`  paper: P0137R1
- 依据文档: cppreference `language/lifetime.html`（transparently replaceable）/ `language/reference.html`；ISO `[basic.life]`（C++17 前 "the original object is transparently replaceable ... the new object is of the same type ... and the original does not have a non-static data member of const-qualified or reference type"，P0137R1 放宽了这一限制）
- 为什么引入: 允许用 placement new 透明替换含引用成员（或 const 成员）的对象，之后用旧名字/指针指代新对象是合法的（如 `std::optional` 类实现）。

## 用例
`struct Ref { int& r; Ref(int& x):r(x){} int get() const; };`，先 `obj(a)`、写 `a=10`，再 `new (&obj) Ref(b)`，写 `obj.r=20` 应落到 `b`，且 `&obj.r == &b`。
三方 `-std=c++17 -O0`：gcc_cc=0 clang_cc=0 ftlc_cc=0，run 全 0，stdout md5 一致 `b50aa4f4a7bf72915e16edef32bbfce7`（`10 10 20 20 1`）→ **支持**。
边界: 含 const 成员的类对象替换 `new (&c) C{R(b)}`（P0137R1 后半）、带指针成员保存地址、带析构函数打印 —— 三方 rc=0/run=0。

## 注意（不是本 feature 的判定）
最初写的「`obj = Ref(b)` 隐式赋值重绑引用」写法 gcc/clang/ftlc **三方都拒**（`use of deleted function`，类含引用成员时隐式 copy assignment 被删除，必须 placement new）→ 该写法本身是 C++17 下就不合法的反例，已改为 placement new 版本。
