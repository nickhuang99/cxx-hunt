# 12-memory — memory library

**判定：ftlc-unsupported**

- **规范**：C++17；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++17 -O0
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=1 ; run_same=n/a
  - gcc run=0 md5=fd7c0a818088b3dfd8759edcc0766144 ; clang run=0 md5=fd7c0a818088b3dfd8759edcc0766144 ; ftlc run=None md5=None
  - ftlc err: `tasks/lib-046/12-memory/case.cpp:4:62: error: no member function named 'construct' in 'std::allocator<int>'`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：内存库页：allocator/addressof
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-svnyavcv
