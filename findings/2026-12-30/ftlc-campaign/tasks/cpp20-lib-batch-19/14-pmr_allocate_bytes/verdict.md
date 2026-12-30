# 14-pmr_allocate_bytes — polymorphic_allocator::allocate_bytes

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/polymorphic_allocator/allocate_bytes.html`（`void* allocate_bytes(size_t nbytes, size_t alignment=alignof(max_align_t))` since C++20）；规范：ISO C++20 [mem.poly.allocator.mem]；提案 P0339R6 / [mem.poly.allocator.mem]
- **为什么引入**：`polymorphic_allocator` 原本只有 `allocate(n)`（按 T 计数）；C++20 加字节级 `allocate_bytes/deallocate_bytes` 与对象级 `allocate_object/new_object/...`，把各种分配统一成「裸字节+对齐」模型，直接和 `memory_resource` 对接。
- **用例**（`case.cpp`）：`pmr::polymorphic_allocator<int>` + `monotonic_buffer_resource`：`allocate_bytes(32,16)` 得 16 对齐非空指针、`allocate_bytes(sizeof(int)*4)` 接着分配、指针差 32、`decltype` 为 `void*`、`resource()` 返回同一 mr。
- **实测**：case.cpp 三方 cc=0 run=0 md5 60589f7739825ca0fd8a93809b078242 一致（`p=1 q=1 diff=32 al16=1|res=1|`）。
- **备注**：未给 alignment 时默认 `alignof(max_align_t)` 在 gcc/clang/ftlc 均 16，故第二块偏移 32 三方一致（`p=1 q=1 diff=32 al16=1|res=1|`）。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
