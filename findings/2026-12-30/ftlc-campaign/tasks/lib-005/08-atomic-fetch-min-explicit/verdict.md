# 08-atomic-fetch-min-explicit - std::atomic<T>::fetch_min (explicit order)

**判定：支持**

- **feature**：std::atomic<T>::fetch_min (explicit order)（P0493R5）
- **page**：cppreference `en/cpp/atomic/atomic/fetch_min.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic/fetch_min.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 2f363bc9f650 | `7 3\n` |
| clang | 0 | 0 | 2f363bc9f650 | `7 3\n` |
| ftlc | 0 | 0 | 2f363bc9f650 | `7 3\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
