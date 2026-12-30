# 11-priority-queue-push-range - std::priority_queue::push_range

**判定：支持**

- **feature**：std::priority_queue::push_range（P1206R7）
- **page**：cppreference `en/cpp/container/priority_queue/push.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/priority_queue/push.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 7805a58bc9b1 | `3 3\n` |
| clang | 0 | 0 | 7805a58bc9b1 | `3 3\n` |
| ftlc | 0 | 0 | 7805a58bc9b1 | `3 3\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
