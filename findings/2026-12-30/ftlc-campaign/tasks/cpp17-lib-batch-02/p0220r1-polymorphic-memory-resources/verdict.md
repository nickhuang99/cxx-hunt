# p0220r1-polymorphic-memory-resources — 支持

**判定：支持**

- **规范**：P0220R1；cppreference memory/memory_resource.html、monotonic_buffer_resource.html；ISO [mem.res]。
- **为什么引入**：让容器内存分配策略在运行期以虚函数方式切换（monotonic/pool/自定义），避免模板参数化 allocator 带来的类型爆炸；P0220R1 引入 memory_resource 及其资源类型与 pmr 容器别名。
- **用例**：`case.cpp` 穿透性用例（典型用法 + 边界/反例）；`neg1.cpp` 负例。
- **实测**（-std=c++17 -O0）：compile: gcc=0 clang=0 ftlc=0；三方 run_rc=0，输出 md5 一致。
- **负例**：compile: gcc=1 clang=1 ftlc=1
- **FTM**：__cpp_lib_memory_resource=201603L 三方相同
- **判定：支持**。
