# 15-error-generic-category — std::generic_category

- **Feature**: std::generic_category
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/generic category.html`
- **规范**: N2241
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=1054b09318ec8442d56ee8c8c2eb1913 ; clang run=0 md5=1054b09318ec8442d56ee8c8c2eb1913 ; ftlc run=0 md5=1054b09318ec8442d56ee8c8c2eb1913
  - gcc out: `'name=generic same=1 msg=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: generic_category singleton, name "generic", message
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-3qpoaopa
