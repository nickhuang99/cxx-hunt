# 14-deque-ctor - std::deque::deque (constructor, from_range C++23)

**判定：支持**

- **feature**：std::deque::deque (constructor, from_range C++23)（P1206R7）
- **page**：cppreference `en/cpp/container/deque/deque.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/deque/deque.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 6bbd94bd9e49 | `3 3 2 3\n` |
| clang | 0 | 0 | 6bbd94bd9e49 | `3 3 2 3\n` |
| ftlc | 0 | 0 | 6bbd94bd9e49 | `3 3 2 3\n` |
- **三方同输出**：true
- **备注**：C++23 from_range constructor: deque(from_range_t, R&&, const Allocator& = Allocator())
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
