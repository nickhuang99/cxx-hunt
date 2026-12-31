# 03-chrono-duration-operator-cmp — duration relational operators

- **Feature**: duration relational operators
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/duration/operator cmp.html`
- **规范**: N2661
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=f8601c5590923b300d658ea7b0110a70 ; clang run=0 md5=f8601c5590923b300d658ea7b0110a70 ; ftlc run=0 md5=f8601c5590923b300d658ea7b0110a70
  - gcc out: `'111111 1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: operator== != < <= > >= on durations
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-soekzwgr
