# 13-container-multimap-rend — std::multimap<int,int>::rend / cend

- **Feature**: std::multimap<int,int>::rend / cend
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/rend.html`
- **规范**: N3337 23
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=ff0ee35414cfc6b984384bb8b538c92f ; clang run=0 md5=ff0ee35414cfc6b984384bb8b538c92f ; ftlc run=0 md5=ff0ee35414cfc6b984384bb8b538c92f
  - gcc out: `'rn=3 last=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: multimap rend/cend iterators (non-empty container)
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-or99pxb5
