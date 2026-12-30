# 06-sys-info-operator-ltlt — std::chrono::operator<<(std::chrono::sys_info)

**判定：DIFF**

- **规范**：C++20；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++20 -O0
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=1 ; run_same=n/a
  - gcc run=0 md5=a68b7ad86ede4adbca0b7f1fc136588b ; clang run=0 md5=a68b7ad86ede4adbca0b7f1fc136588b ; ftlc run=None md5=None
  - ftlc err: `tasks/lib-033/06-sys-info-operator-ltlt/case.cpp:8:29: error: invalid operands 'std::ostringstream' and 'std::chrono::sys_info' to binary 'operator<<'`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：sys_info 的 operator<<（合成 sys_info）
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-j3p5uvgt

## DIFF 查重记录（candidate）

- repro_min.cpp（同目录）
- issue-draft.md（见 lib-033/06- 或 07- 目录）
- dedup-search.txt（GitHub API repo:rysana-os/ftlc 0 命中；本地 1612 issue 快照 0 命中）
