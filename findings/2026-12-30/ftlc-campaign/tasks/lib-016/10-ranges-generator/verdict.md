# 10-ranges-generator - std::ranges (Range generators): std::generator

**判定：支持**

- **feature**：std::ranges (Range generators): std::generator（P2502R2）
- **page**：cppreference `en/cpp/coroutine/generator.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/coroutine/generator.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 6c3f7aff260a | `6 11 21 1\n` |
| clang | 0 | 0 | 6c3f7aff260a | `6 11 21 1\n` |
| ftlc | 0 | 0 | 6c3f7aff260a | `6 11 21 1\n` |
- **三方同输出**：true
- **备注**：Range generators section of the cpp/ranges page: std::generator synchronous coroutine generator (also yields references)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
