# osmods-bot 17 条通知 thread → issue 号 存在性核查（2026-12-31 20:2x CST, HP）

来源：GitHub notifications API `GET /notifications/threads/<id>` 的 `subject.url` 字段（当轮 12:00Z 读到）。

| thread | 当时 subject.url 的 issue 号 | 现在 GET /issues/N |
|---|---|---|
| 28541149939 | 2297 | 404 | An enumerator with the name of its own enum is refused inside a class |
| 28541149357 | 2296 | 404 | Overloads of `std::swap` added by a program are not found |
| 28541147815 | 2295 | 404 | `std::max<>(a, b)` is a syntax error |
| 28541146351 | 2294 | 404 | `std::min(list, comparator)` is not found when the list is a variable |
| 28541145520 | 2293 | 404 | `std::list::sort` refuses a comparator whose `operator()` isn't const |
| 28541144185 | 2292 | 404 | Library uses `last - first` on iterators that are not random access |
| 28541143080 | 2291 | 404 | `asm("name")` after `noexcept` is a syntax error |
| 28541142052 | 2290 | 404 | Returning `__int128` from a function returning `unsigned __int128` is refused |
| 28541141615 | 2289 | 404 | C++: returning a `double` from a function returning `double _Complex` is refused |
| 28541089657 | 2287 | 404 | A using-declaration hides the overloads declared before it |
| 28541088355 | 2286 | 404 | Default template arguments are still evaluated after one has failed, which can recurse without end |
| 28541087180 | 2285 | 404 | Internal compiler error `narrow_by_class` with 16 or more static overloads |
| 28541086474 | 2284 | 404 | Comparing `__int128` with a class ignores the reversed and rewritten operators |
| 28541084732 | 2283 | 404 | `is_trivially_move_constructible` is wrong when a member's move constructor is deleted |
| 28541084287 | 2282 | 404 | Static constexpr member of a class template is evaluated with the class, not at its first use |
| 28541083006 | 2281 | 404 | Specializing a member class through a typedef is silently ignored |
| 28541072877 | 2280 | 404 | Assigning `stdout` has no effect on `printf` |

## 编号存在性扫描 (GET /repos/rysana-os/ftlc/issues/N)

- 200 存在的编号: [2270, 2271, 2272, 2273, 2274, 2275, 2276, 2277, 2278, 2279, 2288, 2317]
- 404 缺失的编号: [2280, 2281, 2282, 2283, 2284, 2285, 2286, 2287, 2289, 2290, 2291, 2292, 2293, 2294, 2295, 2296, 2297, 2298, 2299, 2300, 2301, 2302, 2303, 2304, 2305, 2306, 2307, 2308, 2309, 2310, 2311, 2312, 2313, 2314, 2315, 2316]

## 结论（证据）
- thread API 的 subject.url 确实写着 issues/2295 等号（非 HP 编造；见 thread-28541149939.json 原样 JSON）
- 现在这些号 GET 全部 404；按标题全库搜索 total_count=0；用户 osmods-bot GET /users/osmods-bot 也 404。
- 编号区间 2280–2316 中间只有 2288（nickhuang99 的 support matrix）存在，其余 2280–2287、2289–2316 全 404 → 该段 issue 已从仓库消失（被删/账号被删，非 HP 编错号）。
- 因此 HP 20:12 报的「osmods-bot 17 条 → #2280–#2297」是按 thread API 原样读出的号，当时（12:00Z）是否为真无法再回读；现在这 17 个号不存在，不能作为可引用 issue 号。
- 同理 20:12 说的「亲测复现 #2295 / #2293」的两位号已不存在：HP 的复现测试本身是实测（std::max<>(a,b) ftlc rc=1 vs gcc/clang rc=0；list::sort 非 const 比较器 ftlc rc=1），但对应 issue 号已消失，不能回帖（GET issues/2295/comments 也 404）。
