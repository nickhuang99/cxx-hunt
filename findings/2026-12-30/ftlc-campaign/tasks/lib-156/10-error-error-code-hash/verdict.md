# 10-error-error-code-hash — std::hash<std::error_code>

- **Feature**: std::hash<std::error_code>
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/error code/hash.html`
- **规范**: N2241
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **拒绝**
- **实测**: gcc cc=1 / clang cc=1 / ftlc cc=1 ; run_same=n/a
  - gcc err: `lib-156/10-error-error-code-hash/case.cpp: In function 'int main()':`
  - clang err: `lib-156/10-error-error-code-hash/case.cpp:7:46: error: no member named 'out_of_range' in 'std::errc'; did you mean 'std::out_of_range'?`
  - ftlc err: `lib-156/10-error-error-code-hash/case.cpp:7:57: error: no member named 'out_of_range' in 'std::errc'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: hash of equal error_code equal; different code hashes differ (values 22 vs 34 collision-free)
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-3qpoaopa
