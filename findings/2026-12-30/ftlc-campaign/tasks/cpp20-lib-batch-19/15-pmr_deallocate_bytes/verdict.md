# 15-pmr_deallocate_bytes — polymorphic_allocator::deallocate_bytes

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/polymorphic_allocator/deallocate_bytes.html`（`void deallocate_bytes(void* p, size_t nbytes, size_t alignment=alignof(max_align_t))` since C++20）；规范：ISO C++20 [mem.poly.allocator.mem]；提案 P0339R6 / [mem.poly.allocator.mem]
- **为什么引入**：`allocate_bytes` 的对偶：把字节块按「大小+对齐」还给资源，让 `memory_resource::deallocate(p,bytes,alignment)` 拿到完整三元组（对齐感知的池资源需要 alignment 才能正确归还）。
- **用例**（`case.cpp`）：自定义 `Counting : std::pmr::memory_resource` 记录 `do_deallocate` 收到的 (bytes, alignment)；`allocate_bytes(24,8)+deallocate_bytes(p,24,8)` 与 `allocate_bytes(16)+deallocate_bytes(q,16)`（默认对齐 16）均落到 `do_deallocate`，dels=2；`static_assert(!noexcept(...))`。
- **实测**：case.cpp 三方 cc=0 run=0 md5 b2ff0a00b4d646509bbabb0382aec44c 一致（`dealloc(bytes=24,al=8) dealloc(bytes=16,al=16) dels=2|`）。
- **备注**：`deallocate_bytes` 非 noexcept 是标准行为（gcc `/usr/include/c++/16.2.0/bits/memory_resource.h:181` 无 noexcept；cppreference 未标 noexcept），三方一致（`dealloc(bytes=24,al=8) dealloc(bytes=16,al=16) dels=2|`）。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
