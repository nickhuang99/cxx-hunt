# 17-pmr_new_object — polymorphic_allocator::new_object

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/polymorphic_allocator/new_object.html`（`template<class U, class... Args> U* new_object(Args&&... args)` since C++20）；规范：ISO C++20 [mem.poly.allocator.mem]；提案 P0339R6 / [mem.poly.allocator.mem]
- **为什么引入**：`allocate_object` + `construct` 的组合拳：一次分配并转发参数构造一个 `U`，异常安全（构造抛则释放内存），等价于该 allocator 上的 `new U(args...)`。
- **用例**（`case.cpp`）：`pmr::polymorphic_allocator<std::string>` 的 `new_object<std::string>(literal_hello)` 得结果串；`new_object<int>(42)`、`ai.new_object<int>(7)`；随后 `delete_object` 归还。
- **实测**：case.cpp 三方 cc=0 run=0 md5 0d90c3b8a7d4833d4463d93cd50bcbdc 一致（`s=hello ip=42 ip2=7|ok|`）。
- **备注**：`new_object` 是 `template<class U> U* new_object(...)`，`U` 必须显式写（写 `new_object(7)` 会与 gcc/clang 一致地编译失败）。三方一致（`s=hello ip=42 ip2=7|ok|`）。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
