# 01-cpo — standard library/cpo

**判定：DIFF**

- **规范**：C++20；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++20 -O0
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=false
  - gcc run=0 md5=f356f9f936f5b276ca5228e92de4e409 ; clang run=0 md5=f356f9f936f5b276ca5228e92de4e409 ; ftlc run=0 md5=671a440af4111c3c6405bd5fe2b2db7b
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：CPO 定制点：ranges::iter_move 的 ADL 重载值范畴丢失（左值/右值都走 const 重载）与 ranges::iter_swap 的 ADL 定制走 const 重载（mut 实例）——两者均命中已知 open issue #1056 第 1/2 节（-std=c++20 下同样复现）；证据见本目录 repro_min.cpp / repro_swap.cpp / dedup-search.txt / issue-draft.md
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-4lnegshs
