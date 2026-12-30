# p1165r1-allocator-string-operator-plus — stateful allocator propagation in operator+(basic_string) (P1165R1)

**判定：支持**

- **规范**：cppreference `string/basic_string/operator+`（uses-allocator 语义 note）；ISO `[string.op+]`/`[string.append]`；P1165R1。
- **为什么引入**：带状态 allocator 的 `basic_string` 做 `a + b` 时结果用哪个 allocator 此前不一致（有时直接用 lhs allocator，有时走 SOCCC 复制）；P1165R1 让 `operator+` 的结果 allocator 走 `select_on_container_copy_construction` 一致的规则。
- **正例**：case.cpp：自定义带 id 与 SOCCC 计数器的 IdAlloc，`a+b` 与拷贝构造各统计 SOCCC 次数及结果 allocator id；三方 cc=0 run_rc=0，stdout md5 43a2e04a5fba4e87e9e29e089f051fcd 一致（`r=helloworld alloc_id=101 so_plus=1 so_copy=2 c=hello c_alloc=101`）。
- **边界/负例**：`a + " there"`（const char* 重载，沙盒 n10.cpp）三方 cc=0。
- **FTM**：P1165R1 无独立宏。
- **结论**：支持。
