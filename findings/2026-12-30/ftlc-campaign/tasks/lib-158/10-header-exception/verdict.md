# 10-header-exception — <exception>

- **Feature**: <exception>
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/exception.html`
- **规范**: N3337 18.8
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **DIFF**
- **实测**: gcc cc=1 / clang cc=99 / ftlc cc=0 ; run_same=n/a
  - gcc err: `lib-158/10-header-exception/case.cpp:4:22: error: 'runtime_error' is not a member of 'std'`
  - clang err: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++11', '-O0', '-nostdinc++', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccd`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: exception header: std::exception::what / uncaught_exception
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-r93irhoo
