# 18-pmr_delete_object — polymorphic_allocator::delete_object

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/polymorphic_allocator/delete_object.html`（`template<class U> void delete_object(U* p)` since C++20）；规范：ISO C++20 [mem.poly.allocator.mem]；提案 P0339R6 / [mem.poly.allocator.mem]
- **为什么引入**：`new_object` 的对偶：先 `destroy(p)`（调公开析构）再 `deallocate_object(p,1)`；对应「用同一 allocator 分配并构造」的生命周期闭环，用于容器/手写 pmr 类型元素销毁。
- **用例**（`case.cpp`）：`new_object<std::string>` 后再 `+=` 后 `delete_object`；`D` 自定义析构计数 `dcalls=1`；内部 `new_object<int>(3)` 也 `delete_object`；最后 plain `new_object<int>(1)` + `delete_object`。
- **实测**：case.cpp 三方 cc=0 run=0 md5 db9195254194928f9ef58c82687ca81b 一致（`dcalls=1 del=0|ok|`）。
- **备注**：`del=0` 因本用例用 `monotonic_buffer_resource`（其 deallocate 不做计数），`dcalls=1` 证明析构被正确调用一次。三方一致（`dcalls=1 del=0|ok|`）。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
