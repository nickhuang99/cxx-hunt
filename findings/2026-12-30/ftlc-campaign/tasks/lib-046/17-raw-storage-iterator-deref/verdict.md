# 17-raw-storage-iterator-deref — raw_storage_iterator::operator*

**判定：ftlc-unsupported**

- **规范**：C++17；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++17 -O0
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=1 ; run_same=n/a
  - gcc run=0 md5=50a2fabfdd276f573ff97ace8b11c5f4 ; clang run=0 md5=50a2fabfdd276f573ff97ace8b11c5f4 ; ftlc run=None md5=None
  - ftlc err: `tasks/lib-046/17-raw-storage-iterator-deref/case.cpp:5:3: error: use of undeclared identifier 'raw_storage_iterator'`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：raw_storage_iterator 写入与解引用
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-svnyavcv
