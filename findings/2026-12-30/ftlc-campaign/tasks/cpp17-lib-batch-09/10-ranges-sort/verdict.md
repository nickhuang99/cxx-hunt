# 10-ranges-sort — DIFF（ftlc 在 -std=c++17 接受 C++20 的 std::ranges::sort）

## 判定
**DIFF**（gcc=clang 拒；ftlc 接受 → 候选 bug，查重 0 命中，家族 #1365/#1233/#1330/#1329，issue-draft.md）

## feature / 为什么引入（why）
- feature: `std::ranges::sort`（`<ranges>` + `<algorithm>`，C++20）
- 来源：features 清单把 `ranges::sort` 标为 C++17（cppreference `algorithm/ranges/sort` 页是 C++20 条目，
  本批照清单测试并记录事实）。规范：P0896R4（The One Ranges Proposal），ISO [alg.sorting] ranges 版本。
- why: 把算法按 ranges/concepts 重写，直接接受范围对象（+projection/comparator），取代 `begin()/end()` 对。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/sort.html`

## 用例（case.cpp）
`std::vector<int> v{3,1,2}; std::ranges::sort(v);` —— 最小且必要的穿透性用例：
若实现支持 ranges，则排序结果应为 `1,2,3`；若标准不支持（-std=c++17），则 `<ranges>` 不可用、程序 ill-formed。

## 三方结果（-std=c++17 -O0，见 result.txt / cmd.txt）
| 编译器 | cc | run | stdout |
|---|---|---|---|
| gcc 16.2.0 | 1 | n/a | `error: 'std::ranges' has not been declared` |
| clang 23.1.7 | 1 | n/a | `error: no member named 'ranges' in namespace 'std'` |
| ftlc 0.5.5 | **0** | 0 | `1,2,3`（接受并在 C++17 模式下按 ranges 语义工作） |

## 判定依据
- 标准：`std::ranges` 命名空间与 `ranges::sort` 是 C++20 特性（P0896R4）；`-std=c++17` 下该程序 ill-formed，
  gcc 16.2.0 与 clang 23.1.7（libstdc++ 11）都拒绝 → 正确。
- ftlc 0.5.5 在 `-std=c++17` 下完整接受（<ranges> 可用、ranges::sort 正常工作）→ 接受 ill-formed C++17 程序。
  复验：ftlc `-std=c++17 -dM -E -x c++ /dev/null` 显示 `__cplusplus=202302`、`__cpp_lib_ranges=201911L`，
  且 `-std=c++11/14/17/20/23` 全部输出 `__cplusplus=202302`（ftlc 文档 `docs/differences.md:33-35` 明说
  "Every `-std=c++` value below `c++26` compiles C++23"）→ 这是 docs 声明的设计行为，但按本批四态口径，
  gcc=clang 拒而 ftlc 收仍是 DIFF，是否 by-design 由 HP 裁定。
- 家族先例（均 open）：#1365（chrono::is_clock C++20 泄漏入 C++17）、#1233（pair from tuple）、
  #1330、#1329 —— 同类不同符号。
- 查重：`ranges::sort`（5 命中，无此话题）、`ranges header accepted c++17`（0）、`std::ranges c++17 accept`（0）、
  `"ranges" "c++17"`（5 命中：#66/#3/#175/#541/#218，均无关）→ **0 新命中**，见 `dedup-search.txt`。

## 备注（features 清单口径）
清单把 `ranges::sort` 标成 C++17 —— 这是 cppreference 页面标题外的 `(since C++20)` 误入 since-cxx17 过滤表；
本目录按清单照测，判定以事实为准：特性本体是 C++20，在 -std=c++17 下三方正确行为是「拒绝」。
