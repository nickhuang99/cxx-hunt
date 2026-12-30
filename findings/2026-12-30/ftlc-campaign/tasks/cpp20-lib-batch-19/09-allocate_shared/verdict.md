# 09-allocate_shared — std::allocate_shared / std::allocate_shared_for_overwrite

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/shared_ptr/allocate_shared.html`（`allocate_shared` since C++11；`allocate_shared_for_overwrite` since C++20）；规范：ISO C++20 [util.smartptr.shared.create]；提案 P1969R0 / P1970R2
- **为什么引入**：`allocate_shared` 用**自己的 allocator**（如 `pmr::polymorphic_allocator`）为对象+控制块一次性分配；C++20 加数组重载与 `_for_overwrite`（默认初始化而非值初始化，避免零填充），配合 pmr 内存池使用。
- **用例**（`case.cpp`）：`pmr::polymorphic_allocator<int>` + `monotonic_buffer_resource`：`allocate_shared<int>(al,5)`、`allocate_shared<int[]>(al,3)`、`allocate_shared<int>(al,int(7))`、`allocate_shared_for_overwrite<int>(al)` 赋 9、`allocate_shared_for_overwrite<int[]>(al,2)` 赋 4。
- **实测**：case.cpp 三方 cc=0 run=0 md5 b0b726069302c4778b61b191719abd0f 一致（`a=5 b=1,3 c=7 use=1|ow=9 4|`）。
- **备注**：自定义 allocator 模板因无法 rebind 到内部 tag 被 gcc/clang 拒是标准行为，故改用 `pmr::polymorphic_allocator`（rebind 可行），三方一致。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
