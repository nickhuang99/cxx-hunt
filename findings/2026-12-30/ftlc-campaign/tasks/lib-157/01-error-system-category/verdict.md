# 01-error-system-category — std::system_category

- **Feature**: std::system_category
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/system category.html`
- **规范**: N2241
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=fca4031cabfa9095cda91f9ad5ec4514 ; clang run=0 md5=fca4031cabfa9095cda91f9ad5ec4514 ; ftlc run=0 md5=fca4031cabfa9095cda91f9ad5ec4514
  - gcc out: `'name=system same=1 ok=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: system_category singleton, name "system", message for errno 2
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-7fjmsy1g
