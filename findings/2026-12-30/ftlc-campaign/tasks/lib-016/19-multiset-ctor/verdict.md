# 19-multiset-ctor - std::multiset::multiset (constructor, from_range C++23)

**判定：DIFF**

- **feature**：std::multiset::multiset (constructor, from_range C++23)（P1206R7）
- **page**：cppreference `en/cpp/container/multiset/multiset.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multiset/multiset.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | a5464be09c1b | `4 1 2 4\n3\n` |
| clang | 0 | 0 | a5464be09c1b | `4 1 2 4\n3\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c6a1-6914-71f2-8f96-807b54244873/findings/2026-12-30/ftlc-campaign/tasks/lib-016/19-multiset-ctor/case.cpp:9:22: error: no matching constructor for call to 'std::multiset<int>(const std::from_range_t, std::vector<in`
- **三方同输出**：false
- **备注**：C++23 from_range constructor: multiset(from_range_t, R&&, const Compare& = Compare(), const Allocator& = Allocator()) keeps duplicates
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
