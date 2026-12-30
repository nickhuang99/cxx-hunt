# 13-philox-engine - std::philox_engine / philox4x32

**判定：DIFF**

- **feature**：std::philox_engine / philox4x32（P2075R6）
- **page**：cppreference `en/cpp/numeric/random/philox_engine.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/random/philox_engine.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | bd728cafa939 | `796912209 3522838145\n` |
| clang | 0 | 0 | 0279a552b24b | `3522838145 796912209\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-003/13-philox-engine/case.cpp:3:13: error: use of undeclared identifier 'philox4x32'`
- **三方同输出**：false
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

- **查重**：known #1352（C++26: std::philox_engine / philox4x32 missing from <random> (P2075R6)）— 不重提，见 dedup-search.txt / issue-draft 不新建
