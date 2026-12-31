# 08-08-io-basic-syncbuf-sync — io/basic syncbuf/sync

**判定：拒绝**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic syncbuf/sync.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++20
- **标准命令**：`-std=c++20 -O0`（三方一律）
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=1 ; run_same=n/a
  - ftlc err: `/home/nick/workspace/01a2cb71-9183-7dae-b442-cca9fc1b5c2d/findings/2026-12-30/ftlc-campaign/tasks/lib-129/08-io-basic-syncbuf-sync/case.cpp:8:45: error: no member function named 'str' in 'std::basic_syncbuf<char>'`
  - gcc err: `/home/nick/workspace/01a2cb71-9183-7dae-b442-cca9fc1b5c2d/findings/2026-12-30/ftlc-campaign/tasks/lib-129/08-io-basic-syncbuf-sync/case.cpp:7:19: error: 'int std::basic_syncbuf<_CharT, _Traits, _Allocator>::sync() [with _CharT = char; _Trai`
  - clang err: `/home/nick/workspace/01a2cb71-9183-7dae-b442-cca9fc1b5c2d/findings/2026-12-30/ftlc-campaign/tasks/lib-129/08-io-basic-syncbuf-sync/case.cpp:7:15: error: 'sync' is a protected member of 'std::basic_syncbuf<char>'`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-bOnXil
