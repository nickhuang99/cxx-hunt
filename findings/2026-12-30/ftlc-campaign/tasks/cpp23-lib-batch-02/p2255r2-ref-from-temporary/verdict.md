# p2255r2-ref-from-temporary — reference_constructs_from_temporary / reference_converts_from_temporary (P2255R2)

**判定：支持**

- **规范**：cppreference `types/reference_constructs_from_temporary.html`；P2255R2。
- **为什么引入**：提供实现 [[_is referable_constructible_from_temporary]] 之类的 trait，让库约束在编译期拒绝悬垂引用（如 pair/tuple 构造）。
- **正例**：case.cpp：六个 trait 结果（A..F）+ static_assert；三方 cc=0 run_rc=0 md5 346ac7e197f30a0be50ac496e9a20a98 一致（'A=1 B=1 C=1 D=0 E=0 F=1'）。
- **边界/负例**：D/E 两条负向 static_assert（lvalue 引用不构成 from_temporary）三方一致。
- **FTM**：`__cpp_lib_reference_from_temporary` = 202202L 三方一致。
- **结论**：支持 — 正例三方一致；FTM 一致。
