# 11-out-ptr-fn - std::out_ptr (factory)

**判定：拒绝**

- **feature**：std::out_ptr (factory)（P1132R8 (C++23)）
- **page**：cppreference `en/cpp/memory/out ptr t/out ptr.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/out ptr t/out ptr.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/mnt/sda1/gccdev/install/include/c++/16.2.0/bits/out_ptr.h:216:42: error: no match for 'operator=' (operand types are 'std::default_delete<int>' and 'int**')`
- clang error: `/mnt/sda1/gccdev/install/include/c++/16.2.0/bits/out_ptr.h:216:35: error: no viable overloaded '='`
- ftlc error: `/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-116/11-out-ptr-fn/case.cpp:5:3: error: no matching constructor for call to 'std::unique_ptr<int>(int*, int**)'`
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-116-nthxw2qd。
