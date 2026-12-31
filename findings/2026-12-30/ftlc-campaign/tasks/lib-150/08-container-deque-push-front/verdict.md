# 08-container-deque-push-front — deque::push_front

- **Feature**: deque::push_front
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/deque/push front.html`
- **规范**: N3337 23.3.3
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=ee36598f880a0f2e2c37808c23b9a67b ; clang run=0 md5=ee36598f880a0f2e2c37808c23b9a67b ; ftlc run=0 md5=ee36598f880a0f2e2c37808c23b9a67b
  - gcc out: `'2 2\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: push_front prepends
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-wszv67t1
