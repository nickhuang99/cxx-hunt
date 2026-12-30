# p1006r1-pointer-traits-constexpr — constexpr in std::pointer_traits (P1006R1)

**判定：支持**

- **规范**：cppreference `memory/pointer_traits.html`；ISO `[pointer.traits]`；P1006R1。
- **为什么引入**：pointer_traits 只在指针类型上做编译期属性/转换，应可在常量表达式使用（allocator_traits 等 constexpr 路径依赖）。
- **正例**：case.cpp：`pointer_traits<int*>::pointer_to` 在运行期与 constexpr（`static int g=7; constexpr int* gp = pointer_traits<int*>::pointer_to(g); static_assert(gp == &g);`）使用；`difference_type`/`element_type` static_assert；三方 cc=0 run_rc=0，stdout md5 644dbcbc2d5af80b344680be8f70d66b 一致（`q=20 gp=7 d=0`）。
- **边界/负例**：探针（沙盒 pt2.cpp）自定义 fancy pointer 的 `pointer_to` 三方 cc=0；`constexpr` 内的 fancy pointer 三方同拒（pt5：非字面/静态局部，gcc/clang/ftlc 皆 rc=1），无 DIFF。
- **FTM**：P1006R1 无独立 feature-test macro。
- **结论**：支持。
