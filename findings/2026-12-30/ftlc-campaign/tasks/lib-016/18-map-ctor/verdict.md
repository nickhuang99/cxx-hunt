# 18-map-ctor - std::map::map (constructor, from_range C++23)

**判定：DIFF**

- **feature**：std::map::map (constructor, from_range C++23)（P1206R7）
- **page**：cppreference `en/cpp/container/map/map.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/map.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 19771f1974b8 | `2 10 20 2 2 2\n` |
| clang | 0 | 0 | 19771f1974b8 | `2 10 20 2 2 2\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c6a1-6914-71f2-8f96-807b54244873/findings/2026-12-30/ftlc-campaign/tasks/lib-016/18-map-ctor/case.cpp:10:22: error: no matching constructor for call to 'std::map<int, int>(const std::from_range_t, std::vector<std::p`
- **三方同输出**：false
- **备注**：C++23 from_range constructor: map(from_range_t, R&&, const Compare& = Compare(), const Allocator& = Allocator())
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
