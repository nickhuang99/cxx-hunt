# 03-filesystem — DIFF

- page: `filesystem`  (local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem.html`, no cppreference.org access)
- std: `-std=c++11 -O0`; ftlc 0.5.5 binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (src HEAD 04df8fc49ed8); gcc 16.2.0; clang 23.1.7 (+gcc16 headers)
- three-way compile rc (gcc/clang/ftlc): 1/1/0; run rc: None/None/0; stdout md5: gcc=None clang=None ftlc=3b5d5c3712955042212316173ccf37be

## Verdict: DIFF
gcc=1 clang=1 ftlc=0 error: 'std::filesystem' has not been declared; did you mean 'std::system'?

DIFF：gcc=1 clang=1 ftlc=0 error: 'std::filesystem' has not been declared; did you mean 'std::system'?

- gcc stderr: error: 'std::filesystem' has not been declared; did you mean 'std::system'?
- 详见 repro_min.cpp / dedup-search.txt / issue-draft.md

原始矩阵: result.txt；命令: cmd.txt；用例: case.cpp
