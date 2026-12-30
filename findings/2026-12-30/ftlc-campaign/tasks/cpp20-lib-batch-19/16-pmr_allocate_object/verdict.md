# 16-pmr_allocate_object — polymorphic_allocator::allocate_object

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/polymorphic_allocator/allocate_object.html`（`template<class U> U* allocate_object(size_t n=1)` since C++20）；规范：ISO C++20 [mem.poly.allocator.mem]；提案 P0339R6 / [mem.poly.allocator.mem]
- **为什么引入**：在字节级 `allocate_bytes` 之上给类型化分配：按 `U` 的元素数 n 与 `alignof(U)` 算出字节数并对齐，返回 `U*` 但不构造对象（构造交给 `new_object`/`construct`），比 `allocate(n)` 少一次 rebind 样板。
- **用例**（`case.cpp`）：`polymorphic_allocator<Big>` 的 `allocate_object<Big>(2)` 得 `Big*`、`allocate_object<int>(3)` 得 `int*`；写入/读回元素值；返回类型 `Big*`/`int*`；地址分别对齐 `alignof(Big)`/`alignof(int)`。
- **实测**：case.cpp 三方 cc=0 run=0 md5 4408608ce6d54840973d2f8a25666b98 一致（`p=1 x=1,7 ip=5|types=1,1|aligned=1,1|`）。
- **备注**：模板参数 `U` 必须显式给（`template<class U> U* allocate_object(size_t n=1)`）。三方一致（`p=1 x=1,7 ip=5|types=1,1|aligned=1,1|`）。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
