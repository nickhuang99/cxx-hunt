# 12-align — std::align

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/align.html`（`void* align(std::size_t alignment, std::size_t size, void*& ptr, std::size_t& space)` since C++11）；规范：ISO C++20 [ptr.align]；提案 LWG 2377 / [ptr.align]
- **为什么引入**：从一段缓冲里对齐切出对象需要的内存，并把 `ptr`/`space` 推进到剩余部分（[ptr.align]/2）；是手写 arena/环形缓冲 allocator 的基础；放不下时不改 `ptr`/`space` 返回 `nullptr`。
- **用例**（`case.cpp`）：`buf+1`（space=63）对齐到 16 取 8 字节成功、aligned=1、consumed=16、left=48；space=4 放不下返回 `nullptr` 且 `ptr`/`space` 未动；起点已对齐(off=0) 的边界。
- **实测**：case.cpp 三方 cc=0 run=0 md5 e46313f6887a8daff8a0c386823d8764 一致（`ok=1 aligned=1 consumed=16 left=48|fail=1 untouched=1 sp=4|exact=1 off=0|`）。
- **备注**：`alignment` 非 2 的幂是 Precondition 违反（UB，[ptr.align]/1），未测该路径。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
