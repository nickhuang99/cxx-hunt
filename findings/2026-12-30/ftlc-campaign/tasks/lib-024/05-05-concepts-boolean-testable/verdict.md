# 05-05-concepts-boolean-testable — std::boolean-testable

**判定：支持**

- **规范**：P0898R3；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++20 -O0
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=57b64312c71afebb9abcd14bf87e1217 ; clang run=0 md5=57b64312c71afebb9abcd14bf87e1217 ; ftlc run=0 md5=57b64312c71afebb9abcd14bf87e1217
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：[page concepts/boolean-testable] exposition-only concept boolean-testable（不可命名）→ 经 std::predicate 观测：返回隐式可转 bool 的 Good 满足、explicit operator bool 不满足、operator! 返回非 bool 不满足
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-dy4p_cxl
