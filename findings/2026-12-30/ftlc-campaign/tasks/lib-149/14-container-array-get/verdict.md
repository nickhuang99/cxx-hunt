# 14-container-array-get — std::get(std::array)

- **Feature**: std::get(std::array)
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/array/get.html`
- **规范**: N3337 20.7.4
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=3d36c750a665062e5b12194637d0e988 ; clang run=0 md5=3d36c750a665062e5b12194637d0e988 ; ftlc run=0 md5=3d36c750a665062e5b12194637d0e988
  - gcc out: `'10 99 3.5\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: get<I> on std::array returns element reference
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-soekzwgr
