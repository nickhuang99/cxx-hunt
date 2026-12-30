# 20-multimap-ctor - std::multimap::multimap (constructor, from_range C++23)

**判定：DIFF**

- **feature**：std::multimap::multimap (constructor, from_range C++23)（P1206R7）
- **page**：cppreference `en/cpp/container/multimap/multimap.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/multimap.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | b0dd568290fd | `3 2 2 3\n` |
| clang | 0 | 0 | b0dd568290fd | `3 2 2 3\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c6a1-6914-71f2-8f96-807b54244873/findings/2026-12-30/ftlc-campaign/tasks/lib-016/20-multimap-ctor/case.cpp:10:27: error: no matching constructor for call to 'std::multimap<int, int>(const std::from_range_t, std::vec`
- **三方同输出**：false
- **备注**：C++23 from_range constructor: multimap(from_range_t, R&&, const Compare& = Compare(), const Allocator& = Allocator()) keeps duplicate keys
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
