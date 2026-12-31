# 08-container-stack — stack non-member functions (operator== etc.)

- **Feature**: stack non-member functions (operator== etc.)
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/stack.html`
- **规范**: N3337 23.6.5
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=57b64312c71afebb9abcd14bf87e1217 ; clang run=0 md5=57b64312c71afebb9abcd14bf87e1217 ; ftlc run=0 md5=57b64312c71afebb9abcd14bf87e1217
  - gcc out: `'1 0 0\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: stack page (Non-member functions view): operator== != <
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-ij0w4rha
