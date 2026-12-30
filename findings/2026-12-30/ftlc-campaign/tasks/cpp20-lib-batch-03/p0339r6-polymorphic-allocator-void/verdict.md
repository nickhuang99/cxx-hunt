# p0339r6-polymorphic-allocator-void — polymorphic_allocator<> as a vocabulary type (P0339R6)

**判定：支持**

- **规范**：cppreference `memory_resource/polymorphic_allocator.html`；ISO `[mem.poly.allocator]`；P0339R6。
- **为什么引入**：给 polymorphic_allocator 一个默认模板参数（std::byte）和特化之间的转换，使 `polymorphic_allocator<>` 成为通用词汇类型（pmr 容器互操作/单参数构造）。
- **正例**：case.cpp：`polymorphic_allocator<>` 默认构造、`new_object`/`delete_object`、`pmr::vector`/`pmr::string`、`vector.get_allocator()` 转 `polymorphic_allocator<>`；三方 cc=0 run_rc=0，stdout md5 ff20d1c7dbad57c41f5d39525a802fed 一致（`got=42 vsize=4 same_res=1 s=hello`）。
- **边界/负例**：`static_assert(is_same_v<polymorphic_allocator<>, polymorphic_allocator<std::byte>>)` 三方同过；`resource()` 与 get_default_resource() 一致。
- **FTM**：`__cpp_lib_polymorphic_allocator` 三方同为 201902L（一致）。
- **结论**：支持。
