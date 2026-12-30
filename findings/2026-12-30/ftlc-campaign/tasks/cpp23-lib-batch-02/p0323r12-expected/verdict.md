# p0323r12-expected — <expected> (P0323R12 + P2549R1)

**判定：支持**

- **规范**：cppreference `utility/expected.html`；P0323R12、P2549R1。
- **为什么引入**：返回类型显式携带值或错误而不抛异常；P2549R1 补 and_then/transform/or_else 单子操作。
- **正例**：case.cpp：expected<int,string> 的值/错误路径、monadic and_then/transform/or_else、expected<void,int>、value() 不出异常（caught=0）；三方 cc=0 run_rc=0 md5 44b5ec990566db5d3ec486d245b12485 一致。
- **边界/负例**：try/catch 计数 0（value() 在 carrying value 时不抛）三方一致。
- **FTM**：`__cpp_lib_expected`：ftlc=202202L vs gcc/clang=202211L → 值旧，属已知 #701，不另报。
- **结论**：支持 — 功能支持；__cpp_lib_expected=202202L vs 202211L 属 #701。
