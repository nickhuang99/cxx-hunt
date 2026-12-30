# 11-constexpr-iterator - ConstexprIterator (std::array / string_view / span iterators in constant evaluation)

**判定：支持**

- **feature**：ConstexprIterator (std::array / string_view / span iterators in constant evaluation)（P0896R4）
- **page**：cppreference `en/cpp/named_req/ConstexprIterator.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/ConstexprIterator.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | f4e20be3861c | `10 121 6 6\n` |
| clang | 0 | 0 | f4e20be3861c | `10 121 6 6\n` |
| ftlc | 0 | 0 | f4e20be3861c | `10 121 6 6\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
