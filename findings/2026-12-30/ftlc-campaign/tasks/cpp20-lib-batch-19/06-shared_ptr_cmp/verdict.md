# 06-shared_ptr_cmp — shared_ptr operator== / != / < / <= / > / >= / <=>

- **判定**：**DIFF**（case.cpp 三方一致；负向探针三方不一 → 新缺陷候选，repro_min.cpp / dedup-search.txt / issue-draft.md 同目录）
- **页面/规范**：cppreference 本地 `memory/shared_ptr/operator_cmp.html`（operator==/!=/</<=/>/>=/<=> 与 nullptr 比较，since C++11/20）；规范：ISO C++20 [util.smartptr.shared.cmp]；提案 P1614R2 / [util.smartptr.shared.cmp]
- **为什么引入**：C++20 起 `shared_ptr` 的关系比较全部改写为 `<=>`（`compare_three_way()(a.get(), b.get())`，返回 `strong_ordering`），并保留 `== nullptr` / `<=> nullptr`；同样服务于关联容器 key。
- **用例**（`case.cpp`）：case.cpp：`a==a`/`a!=b`、`a<=>b` 符号、`z<=>a` 为负、`a==nullptr`/`z==nullptr`/`nullptr==z`、`z<a`/`a>z`、`decltype(a<=>b)==std::strong_ordering`。三方 cc=0 run=0 md5 一致。
- **实测**：case.cpp 三方 cc=0 run=0 md5 16c68b391a9dfec2a140dc3c574b0fac 一致（`eq=1 ne=1|sp3=-1 null_lt=1|nullcmp=011|mixed=1,1|type=1|`）。
- **备注**：**DIFF 探针 `shared_ptr_cmp_hetero.cpp`（新缺陷候选；repro_min.cpp / dedup-search.txt / issue-draft.md 同目录）**：`shared_ptr<int>` 与 `shared_ptr<long>` 的 `==`/`<`/`<=>` gcc/clang 拒绝（`shared_ptr.h:555` comparison of distinct pointer types；`compare_three_way` 无匹配），ftlc cc=0 输出 `0 1 0`——`memory.hpp:683-690` 模板对 `T`/`U` 无约束、返回 `strong_ordering` 而非按指针做类型兼容检查。主判 **DIFF**。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
