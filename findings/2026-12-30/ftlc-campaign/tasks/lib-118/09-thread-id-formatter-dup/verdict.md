# 09-thread-id-formatter-dup - std::formatter<std::thread::id> (dup page)

**判定：支持**

- **feature**：std::formatter<std::thread::id> (dup page)（P2592R3 (C++23)）
- **page**：cppreference `en/cpp/thread/thread/id/formatter.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/thread/id/formatter.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | b026324c6904 | `1\n` |
| clang | 0 | 0 | b026324c6904 | `1\n` |
| ftlc | 0 | 0 | b026324c6904 | `1\n` |
- **三方同输出**：true
- **备注**：duplicate page within batch — aspect: format spec width/align on thread::id
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-118-ori8e859。
