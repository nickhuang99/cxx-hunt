# 14-container-vector-emplace-back — vector::emplace_back

- **Feature**: vector::emplace_back
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/vector/emplace back.html`
- **规范**: N3337 23.3.6
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=26c8b58e0b16204770918a11ad3163ec ; clang run=0 md5=26c8b58e0b16204770918a11ad3163ec ; ftlc run=0 md5=26c8b58e0b16204770918a11ad3163ec
  - gcc out: `'5 1 aaa\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: vector::emplace_back in place construction
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-6uml9h5w
