# 14-header-stop-token - header/stop_token

**判定：支持**

- **feature**：header/stop_token（P0660R10）
- **page**：cppreference `en/cpp/header/stop_token.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/stop_token.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | d4b5faa4c9f3 | `nstop=0\nreq=1,0 cb=1 stopped=1\nlate=1\ndef=0 poss=0\nmoved=1 old=0\ncmp=1\njthread_stop=1\n` |
| clang | 0 | 0 | d4b5faa4c9f3 | `nstop=0\nreq=1,0 cb=1 stopped=1\nlate=1\ndef=0 poss=0\nmoved=1 old=0\ncmp=1\njthread_stop=1\n` |
| ftlc | 0 | 0 | d4b5faa4c9f3 | `nstop=0\nreq=1,0 cb=1 stopped=1\nlate=1\ndef=0 poss=0\nmoved=1 old=0\ncmp=1\njthread_stop=1\n` |
- **三方同输出**：true
- **备注**：<stop_token>: stop_source/stop_token/stop_callback, callback fires exactly once on request_stop (incl. late registered), default stop_token stop_possible()==false, stop_source move, token equality, std::jthread + get_stop_token.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
