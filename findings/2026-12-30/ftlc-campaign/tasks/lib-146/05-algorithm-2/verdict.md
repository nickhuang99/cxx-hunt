# 05-algorithm-2 - algorithm: non-modifying sequence ops

**判定：DIFF**

- **feature**：algorithm: non-modifying sequence ops（N3337）
- **page**：cppreference `en/cpp/algorithm.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm.html`
- **标准**：-std=c++11

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | f2e1e0d101bb | `c2=2 cnt=2 adj=-331350000\n` |
- gcc error: `/home/nick/workspace/01a2cb71-928a-7a3c-87a6-02480b834b9e/findings/2026-12-30/ftlc-campaign/tasks/lib-146/05-algorithm-2/case.cpp:8:9: error: cast from '__gnu_cxx::__normal_iterator<int*, std::vector<int> >::pointer' {aka 'int*'} to 'int' l`
- clang error: `/home/nick/workspace/01a2cb71-928a-7a3c-87a6-02480b834b9e/findings/2026-12-30/ftlc-campaign/tasks/lib-146/05-algorithm-2/case.cpp:8:9: error: cast from pointer to smaller type 'int' loses information`
- **三方同输出**：false
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
