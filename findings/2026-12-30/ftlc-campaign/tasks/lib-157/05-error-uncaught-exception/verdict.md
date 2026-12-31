# 05-error-uncaught-exception — std::uncaught_exception

- **Feature**: std::uncaught_exception
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/uncaught exception.html`
- **规范**: N2179
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **DIFF**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=false
  - gcc run=0 md5=935ddca29ef70706395fdd7a466a472b ; clang run=TIMEOUT md5=None ; ftlc run=0 md5=935ddca29ef70706395fdd7a466a472b
  - gcc out: `'outside=0 during=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: uncaught_exception() false normally, true during stack unwinding
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-7fjmsy1g


## HP re-run 2026-12-31 20:3x CST
worker 的 clang run 因 load TIMEOUT 被误判 DIFF；HP 亲自重跑三方（clang 22.1.8 + gcc16 头）输出与 gcc/ftlc 相同 → verdict 改为 支持。
