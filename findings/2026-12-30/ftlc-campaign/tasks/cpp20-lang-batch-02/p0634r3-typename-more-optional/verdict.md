# p0634r3-typename-more-optional — 判定: DIFF

**feature**: Make typename more optional
**paper**: P0634R3

**特性**：P0634R3「Make typename more optional」（C++20；gcc 9 / clang 16 / msvc 19.29）。**为什么引入**：C++20 前模板定义内每个命名类型的依赖限定名都要写 `typename`；P0634R3 规定在「只有类型名能合法出现」的上下文中（别名声明 type-id、尾置返回类型、static_cast/new 的 type-id、类型模板参数默认实参、类成员声明、参数声明等）可省略（cppreference `language/dependent_name.html` §The typename disambiguator for dependent names："In some contexts, only type names can validly appear ... no typename is required (since C++20)"）。

**正例 case.cpp**：别名模板 / 尾置返回 / static_cast / new 类型 / 模板参数默认实参 / 类成员声明与成员函数参数 / 基类说明符 — 三方 cc=0，输出 `9 41 5 6 8 9 9 4 11 3`（md5 af6448b88cc787cd47eeeac27e5edd91）一致。

**反例 neg_needs_typename.cpp**（模板体内 `S<T>::type x = 3;` 不是 type-only 上下文，仍需 typename）：gcc 16.2.0 cc=1（`need 'typename' before 'S<T>::type'`）；clang 23.1.7 cc=1（`expected ';' after expression`）；**ftlc cc=0 接受**（`-std=c++17` 也接受）。→ 缺失 typename 诊断。

**查重**：GitHub search `typename dependent scope` → #1111 open（相反方向：`T::type * p` 被当声明）；`missing typename` 0 命中；本团队 #1211-#1263 无重复。见 `issue-draft.md`。

**判定：DIFF**（正例三方一致支持；反例 gcc=clang 拒，ftlc 接受 → 候选 bug）。
