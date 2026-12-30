# p2711r1-view-multiparam-explicit — 判定: 支持

**特性**：P2711R1「Making Multi-Param Constructors Of Views explicit」（C++23, LWG3714）
**为什么引入**：把 view 的多参数构造函数（如 `take_view(V, n)`、`drop_view(V, n)`、`subrange(...)`）定为 explicit，避免隐式初始化列表转换成 view 而产生意外截取。cppreference `ranges/view.html` / `ranges/drop_view.html` DR 表 LWG3714 (P2711R1)，`language/explicit.html`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`std::ranges::take_view tv{v, 2}` 直接初始化成功；`is_convertible_v<vector<int>&, take_view<ref_view<...>>> == false`；`is_constructible_v<take_view<ref_view<...>>, vector<int>&, int> == true`；`subrange sr{v.begin(), v.end()}` 可构造；三方 cc=0、run_rc=0（空输出 md5 d41d8cd98f00b204e9800998ecf8427e）。

**反例 neg_copy_init.cpp**：`take_view<...> tv = {v, 2};`（copy-init 调用 explicit ctor）→ 三方 cc=1（gcc `would use explicit constructor`；clang `chosen constructor is explicit in copy-initialization`；ftlc `converting to '__ranges_take_view<__ranges_ref_view<std::vector<int>>>' from initializer list would use explicit constructor`）。
**判定：支持**。
