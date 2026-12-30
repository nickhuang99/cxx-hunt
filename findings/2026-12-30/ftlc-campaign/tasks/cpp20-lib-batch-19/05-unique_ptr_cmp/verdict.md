# 05-unique_ptr_cmp — unique_ptr operator== / != / < / <= / > / >= / <=>

- **判定**：**DIFF**（case.cpp 三方一致；负向探针三方不一 → 新缺陷候选，repro_min.cpp / dedup-search.txt / issue-draft.md 同目录）
- **页面/规范**：cppreference 本地 `memory/unique_ptr/operator_cmp.html`（==, !=, <, <=, >, >=, <=>, 以及与 nullptr 的比较，since C++11/20）；规范：ISO C++20 [unique.ptr.special]；提案 P1614R2 / [unique.ptr.special]
- **为什么引入**：C++20 用 `operator<=>` + 重写的 `==` 取代 C++17 的四个关系运算符（P1614R2），并保留与 `nullptr` 的一整套比较，让智能指针能作为关联容器的 key。
- **用例**（`case.cpp`）：case.cpp：`a==a`/`a!=b`、`z<b`、`a<=b||a>b`、`z<=a`、`a>=z`、`a<=>b` 与 `z<=>a` 符号、`a==nullptr`/`z==nullptr`/`nullptr==z`、跨 cv 的 `unique_ptr<int>` vs `unique_ptr<const int>` 比较、`decltype(a<=>b)==std::strong_ordering`。三方 cc=0 run=0 md5 一致。
- **实测**：case.cpp 三方 cc=0 run=0 md5 d3dfed735c58a881e4436e882ca8e64d 一致（`eq=1 ne=1 lt_lo=1|rel=111|sp3=-1,1 null=0,1,1|hetero=1,0|type=1|`）。
- **备注**：**DIFF 探针 `unique_ptr_cmp_hetero.cpp`（新缺陷候选；repro_min.cpp / dedup-search.txt / issue-draft.md 同目录）**：`std::unique_ptr<int>` 与 `std::unique_ptr<long>` 的 `==`、`<`、`<=>` 在 gcc/clang 编译失败（`comparison between distinct pointer types ... lacks a cast`；[unique.ptr.special]/3、/5 Mandates、/11 `three_way_comparable_with`），而 ftlc cc=0 输出 `0 1 0`——`src/rt/prelude/memory.hpp:226-228` 的模板 `operator==`/`<`/`<=>` 对 `T`/`U` 无约束、指针比较不检查类型兼容。同一漏洞在普通表达式 `int* == long*` 上 ftlc 同样接受（一般性的不同指针类型比较被接受，探针见 dedup-search.txt），但本批聚焦智能指针特化。主判 **DIFF**（case.cpp 三方一致，异在负向探针）。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
