# 09-suspend-always - std::suspend_always

**判定：支持**

- **feature**：std::suspend_always（N/A (C++20)）
- **page**：cppreference `en/cpp/coroutine/suspend_always.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/coroutine/suspend_always.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 8060c56728fc | `0\n0 0\n` |
| clang | 0 | 0 | 8060c56728fc | `0\n0 0\n` |
| ftlc | 0 | 0 | 8060c56728fc | `0\n0 0\n` |
- **三方同输出**：true
- **备注**：await_ready()==false, await_suspend/await_resume no-ops (constexpr, noexcept)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
