# 17-17-coroutine-noop-coroutine-promise — coroutine/noop coroutine promise

**判定：拒绝**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/coroutine/noop coroutine promise.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++20
- **标准命令**：`-std=c++20 -O0`（三方一律）
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=1 ; run_same=n/a
  - ftlc err: `/home/nick/workspace/01a2cb71-9183-7dae-b442-cca9fc1b5c2d/findings/2026-12-30/ftlc-campaign/tasks/lib-126/17-coroutine-noop-coroutine-promise/case.cpp:6:110: error: no member named 'from_promise' in 'std::coroutine_handle<std::noop_coroutin`
  - gcc err: `/home/nick/workspace/01a2cb71-9183-7dae-b442-cca9fc1b5c2d/findings/2026-12-30/ftlc-campaign/tasks/lib-126/17-coroutine-noop-coroutine-promise/case.cpp:6:110: error: 'from_promise' is not a member of 'std::__n4861::coroutine_handle<std::__n4`
  - clang err: `/home/nick/workspace/01a2cb71-9183-7dae-b442-cca9fc1b5c2d/findings/2026-12-30/ftlc-campaign/tasks/lib-126/17-coroutine-noop-coroutine-promise/case.cpp:6:110: error: no member named 'from_promise' in 'std::coroutine_handle<noop_coroutine_pro`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-bOnXil
