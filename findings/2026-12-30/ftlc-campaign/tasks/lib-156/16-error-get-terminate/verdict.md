# 16-error-get-terminate — std::get_terminate

- **Feature**: std::get_terminate
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/get terminate.html`
- **规范**: N2179
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=3f882c88fbd3eae76501f89ccd3d9414 ; clang run=0 md5=3f882c88fbd3eae76501f89ccd3d9414 ; ftlc run=0 md5=3f882c88fbd3eae76501f89ccd3d9414
  - gcc out: `'cur=1 restored=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: get_terminate returns the handler installed by set_terminate
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-3qpoaopa
