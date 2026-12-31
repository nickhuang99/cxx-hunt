# 06-container-vector-bool — std::vector<bool>

- **Feature**: std::vector<bool>
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/vector bool.html`
- **规范**: N3337 23.3.7
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=d9ea5914a98311a469db00406c85e2dc ; clang run=0 md5=d9ea5914a98311a469db00406c85e2dc ; ftlc run=0 md5=d9ea5914a98311a469db00406c85e2dc
  - gcc out: `'3 1 0\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: vector<bool> header page (Helper classes view): size/index/is proxy
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-6uml9h5w
