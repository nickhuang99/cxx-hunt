# 19-pointer_traits — std::pointer_traits

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/pointer_traits.html`（`template<class Ptr> struct pointer_traits;` 及 `pointer_traits<T*>` 特化，since C++11；C++20 加 `constexpr`）；规范：ISO C++20 [pointer.traits]；提案 LWG 1479 / [pointer.traits]
- **为什么引入**：`pointer_traits` 把 fancy pointer 的差异（`element_type`/`difference_type`/`pointer`/`rebind`/`pointer_to`）统一成标准查询，`allocator_traits` 靠它推导默认值；C++20 起 `element_type` 可以从类模板特化首参推断，并加 `to_address`。
- **用例**（`case.cpp`）：`pointer_traits<int*>`：`element_type=int`、`pointer=int*`、`difference_type=ptrdiff_t`、`rebind<double>=double*`、`pointer_to(x)==&x`；自定义 `Ptr<Node>` 特化：`element_type`、`rebind<char>`、`pointer_to`；无 `element_type` 成员的 `Ptr<int>` 走类模板首参推断得 `int`。
- **实测**：case.cpp 三方 cc=0 run=0 md5 d5bc39fb34e5b62406d0f6e00041280a 一致（`ptrp=1|custom=1 val=9|elem=1|`）。
- **备注**：C++20 的 `/*element-type-of*/` 规则让 `Ptr<int>`（无 `element_type` 成员）也能得 `int`，三方一致（`ptrp=1|custom=1 val=9|elem=1|`）。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
