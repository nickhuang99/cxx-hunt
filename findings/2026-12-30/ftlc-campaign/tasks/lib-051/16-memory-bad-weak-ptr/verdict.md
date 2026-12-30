# 16-memory-bad-weak-ptr — 支持

- page: `memory/bad weak ptr`  (local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/bad_weak_ptr.html`, no cppreference.org access)
- std: `-std=c++11 -O0`; ftlc 0.5.5 binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (src HEAD 04df8fc49ed8); gcc 16.2.0; clang 23.1.7 (+gcc16 headers)
- three-way compile rc (gcc/clang/ftlc): 0/0/0; run rc: 0/0/0; stdout md5: gcc=674441960ca1ba2de08ad4e50c9fde98 clang=674441960ca1ba2de08ad4e50c9fde98 ftlc=674441960ca1ba2de08ad4e50c9fde98

## Verdict: 支持
三方 cc=0 run=0 同输出 md5=674441960ca1

三方均编译成功并运行，stdout 逐字节一致 (md5 674441960ca1ba2de08ad4e50c9fde98)。case.cpp 为穿透性用法（典型用法 + 边界/返回码断言）。

原始矩阵: result.txt；命令: cmd.txt；用例: case.cpp
