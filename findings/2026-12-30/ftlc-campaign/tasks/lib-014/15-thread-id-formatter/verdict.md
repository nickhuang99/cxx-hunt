# 15-thread-id-formatter - std::formatter<std::thread::id>

**判定：DIFF**

- **feature**：std::formatter<std::thread::id>（P2693R1）
- **page**：cppreference `en/cpp/thread/thread/id/formatter.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/thread/id/formatter.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | 02949dff954f | `eq_lt=1 w20=36 d=36\n` |
- gcc error: `/home/nick/workspace/01a2c6a1-68cf-72e1-b55f-188f1cd5d835/findings/2026-12-30/ftlc-campaign/tasks/lib-014/15-thread-id-formatter/case.cpp:11:31: error: call to consteval function 'std::basic_format_string<char, std::thread::id&>("{:d}")' is`
- clang error: `/home/nick/workspace/01a2c6a1-68cf-72e1-b55f-188f1cd5d835/findings/2026-12-30/ftlc-campaign/tasks/lib-014/15-thread-id-formatter/case.cpp:11:31: error: call to consteval function 'std::basic_format_string<char, std::thread::id &>::basic_for`
- **三方同输出**：false
- **备注**：NEW candidate -> issue-draft.md (dedup 0)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
