# 20-uses_allocator — std::uses_allocator / uses_allocator_construction_args

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/uses_allocator.html`（`uses_allocator<T,Alloc>` since C++11；`uses_allocator_construction_args` / `make_obj_using_allocator` / `uninitialized_construct_using_allocator` since C++20）；规范：ISO C++20 [allocator.uses]；提案 P0591R4 / [allocator.uses]
- **为什么引入**：`uses_allocator` 判断类型 `T` 是否接受 `Alloc` 参数，让容器在构造/拷贝/移动时把 allocator 传播给元素（[allocator.uses] 三种约定：prefix `allocator_arg`、suffix、不用）；C++20 加 `uses_allocator_construction_args` 把「按约定拼接构造参数」自动化（P0591R4）。
- **用例**（`case.cpp`）：`uses_allocator` 对 `string`/`WithAlloc` 为真、`int`/`NoAlloc` 为假、跨 allocator 可转换为真；`uses_allocator_construction_args<std::string>(alloc,"hi")` 拼参再 `make_from_tuple`；suffix-convention `Trailing` 构造参数对为 2 个（`nargs=2`）；`make_obj_using_allocator<Trailing>(al,6)` 得 `v=6,a=1`；`pair<int,int>` 的参数元组长度为 3（pair 特例）；`uses_allocator_v` 变量模板。
- **实测**：case.cpp 三方 cc=0 run=0 md5 8e97bb731b0e0b546ba2e74b432844f7 一致（`u=1,0,1,1|conv=1,0|s=hi|tr=5,1 nargs=2|obj=6,1|pair=3|`）。
- **备注**：`Trailing` 走 trailing-allocator convention `T(args..., alloc)`；`make_obj_using_allocator` 传值返回。三方一致（`u=1,0,1,1|conv=1,0|s=hi|tr=5,1 nargs=2|obj=6,1|pair=3|`）。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
