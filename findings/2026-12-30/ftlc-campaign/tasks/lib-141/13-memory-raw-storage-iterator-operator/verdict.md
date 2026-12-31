# 13-memory-raw-storage-iterator-operator - std::raw_storage_iterator::operator*

**判定：ftlc-unsupported**

- **feature**：std::raw_storage_iterator::operator*（C++11）
- **page**：cppreference `en/cpp/memory/raw storage iterator/operator*.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/raw storage iterator/operator*.html`
- **标准**：-std=c++17

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | e77b285dd233 | `v=7,8\n` |
| clang | -1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- clang error: `Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++17', '-O0', '-nostdinc++', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu', '`
- ftlc error: `/home/nick/workspace/01a2cb71-928a-7a3c-87a6-02480b834b9e/findings/2026-12-30/ftlc-campaign/tasks/lib-141/13-memory-raw-storage-iterator-operator/case.cpp:8:5: error: use of undeclared identifier 'raw_storage_iterator'`
- **三方同输出**：false
- **备注**：ftlc: use of undeclared identifier 'raw_storage_iterator' (std::raw_storage_iterator not implemented in ftlc; same as wave-1 lib-047/17 raw-storage-iterator-deref; documented/ftlc-unsupported)
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
