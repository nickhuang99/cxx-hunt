# p0602r4-variant-optional-triviality — DR17: variant/optional propagate copy/move triviality (P0602R4)

**判定：支持**

- **规范**：cppreference `utility/optional.html`、`utility/variant.html`；ISO `[optional.optional]`/`[variant.variant]`；P0602R4。
- **为什么引入**：optional/variant 的拷贝/移动/析构平凡性应随所含类型传播（trivially copyable 类型保持可平凡复制，编译器可 memcpy/寄存器传递）。
- **正例**：case.cpp：`static_assert` 验证 `optional<int>`、`optional<Trivial>`、`variant<int,double>` 的 trivially copy/move constructible/assignable/destructible；运行时复制 engaged/empty optional 与 variant 并打印值。三方 cc=0 run_rc=0，stdout md5 84247956a518893efba38f3a9c4289d2 一致（`b=5 e=-1 ec_has=0 v=3.5 vc=3.5 ve=0`）。
- **边界/负例**：`optional<NonTrivial>`（含 std::string）`!is_trivially_copy_constructible`；`variant<int,NonTrivial>` 同；三方同过 static_assert。
- **FTM**：`__cpp_lib_variant` ftlc=202102L vs gcc/clang=202106L → 已知 #701 族（宏值旧），不另报。
- **结论**：支持（功能与平凡性传播三方一致）。
