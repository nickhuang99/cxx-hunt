# 12-leap-second-operator-cmp — std::chrono::leap_second::operator cmp

**判定：ftlc-unsupported**

- **规范**：C++20；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++20 -O0
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=1 ; run_same=n/a
  - gcc run=0 md5=155c21c8f1429f416884cbbd000923f5 ; clang run=0 md5=155c21c8f1429f416884cbbd000923f5 ; ftlc run=None md5=None
  - ftlc err: `tasks/lib-033/12-leap-second-operator-cmp/case.cpp:5:20: error: FTLC does not support a time-zone database (time zones other than UTC)`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：leap_second 的 ==/!= 与 <=>
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-j3p5uvgt

## 备注

- ftlc documented limitation: no tzdb (get_tzdb.leap_seconds unsupported); gcc/clang run 27 leap seconds same md5 (no issue)
