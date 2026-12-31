# 12-thread-future-errc-make-error-condition — thread/future errc/make error condition

**判定：支持**

- **页面**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/cpp/thread/future_errc/make_error_condition.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **标准**：-std=c++11 -O0（pages.tsv std 列 = C++11）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run_rc=0 md5=4439a7a296ee24e78e402d0cd534fa27 ; clang run_rc=0 md5=4439a7a296ee24e78e402d0cd534fa27 ; ftlc run_rc=0 md5=4439a7a296ee24e78e402d0cd534fa27
- **用例**：`case.cpp`（最小穿透用例）；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：make_error_condition(errc) overload; known #1618 family (ADL lookup under -std=c++11)
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-5ak4sadx
