# 16-file-stream-native-handle — DIFF

**Feature**: Native handles in file streams (FTM)* — P1759R6
**Why introduced**: P1759R6 adds native_handle() to basic_filebuf/basic_ifstream/basic_ofstream/basic_fstream (and a native_handle_type typedef) so the OS file descriptor can be obtained.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ifstream/native_handle.html ; /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_fstream/native_handle.html

## 穿透性用例
- `case.cpp` (positive/penetrating) + `min_native_handle.cpp` (minimal repro / negative probe).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 1/None | 1/None | false |
| min_native_handle.cpp | 0/0 | 1/None | 1/None | false |

**FTM**: __cpp_lib_fstream_native_handle: ftlc=(undefined) gcc=202306L clang=(undefined)

**Verdict: DIFF** — case.cpp + min_native_handle.cpp: gcc cc=0 run=0 "ifstream_handle_nonneg=1 ofstream_handle_nonneg=1" (md5 52c92d28f1f09b541789d05739ca0699). ftlc cc=1 "no member function named 'native_handle' in 'std::basic_ifstream<char>'". clang 23.1.7 cc=1 (libstdc++11 lacks native_handle). ftlc has no __cpp_lib_fstream_native_handle. -> DIFF (gcc implements, ftlc does not; clang cannot confirm with the libstdc++11 header).

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
