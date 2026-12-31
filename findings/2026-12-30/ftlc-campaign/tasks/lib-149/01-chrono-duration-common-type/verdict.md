# 01-chrono-duration-common-type — std::common_type<std::chrono::duration>

- **Feature**: std::common_type<std::chrono::duration>
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/duration/common type.html`
- **规范**: N2661
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=4bec6c98f98f53edbb5a1ec6830ad3cc ; clang run=0 md5=4bec6c98f98f53edbb5a1ec6830ad3cc ; ftlc run=0 md5=4bec6c98f98f53edbb5a1ec6830ad3cc
  - gcc out: `'1 1 1 1000\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: common_type of two duration types = duration<common rep, gcd(period)>
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-soekzwgr
