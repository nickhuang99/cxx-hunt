# 03-container-deque-emplace-front — deque::emplace_front

- **Feature**: deque::emplace_front
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/deque/emplace front.html`
- **规范**: N3337 23.3.3
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=93fe976795515caf6e424ed64620769f ; clang run=0 md5=93fe976795515caf6e424ed64620769f ; ftlc run=0 md5=93fe976795515caf6e424ed64620769f
  - gcc out: `'1 2 2\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: emplace_front prepends in place
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-wszv67t1
