# 17-p3370r1-c23-headers — 判定: DIFF

**特性**：P3370R1 Added new library headers from C23（C++26）
**为什么引入**：把 C23 新头 <stdckdint.h>、<stdbit.h>、<stdatomic.h> 等加入 C++ 标准库。
**规范 / 文档**：cppreference local: en/cpp/header.html（<stdckdint.h>/<stdbit.h> (C++26)）；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/version.syn.html（`__cpp_lib_stdckdint_h`、`__cpp_lib_stdbit_h`）。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`#include <stdckdint.h>` + `#include <stdbit.h>`，`ckd_add(&r, INT_MAX, 1)`（溢出→true，r 回绕）、`stdc_leading_zeros(1u)`。**gcc cc=0 输出 `1 -2147483648 31`（md5 8263981bd0531697c69301f8149af89b）；clangctl(gcc16 headers) cc=0 同 md5**；clang23+/usr/include/c++/11 cc=1（`'stdbit.h' file not found`，旧 header）。
- **ftlc cc=1**：`error: use of undeclared identifier 'ckd_add'`（ftlc 无 <stdckdint.h>/<stdbit.h>）；min/min.cpp（只 include <stdckdint.h> + ckd_add）→ **gcc cc=0、clang23(+/usr/include/c++/11) cc=0（<stdckdint.h> 从 /usr/lib/gcc/.../include 找到？实测 clang cc=0）、ftlc cc=1**。
- **FTM**：`__cpp_lib_stdckdint_h`/`__cpp_lib_stdbit_h` ftlc 未定义、gcc 202603L（#701 家族）。
- **判定依据**：gcc(=clangctl) 接受运行、ftlc 拒绝 → DIFF 候选（查重 `stdckdint` total=0）。

**判定：DIFF**
