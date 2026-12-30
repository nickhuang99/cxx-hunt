# 11-11-types-is-pointer-interconvertible-with-class — std::is_pointer_interconvertible_with_class

**判定：支持**（三方数据形态：gcc cc=0 / clang cc=1 / ftlc cc=0；gcc==ftlc 逐字节一致，clang cc=1 为该 clang 23.1.7 缺 __builtin_* 的 +libstdc++16 组合限制，非 ftlc 差异 — 沿用 lib-011 惯例）

- **规范**：P0466R5；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++20 -O0
- **实测**：gcc cc=0 / clang cc=1 / ftlc cc=0 ; run_same=n/a
  - gcc run=0 md5=fa1c53cfad89089136b377113339ff82 ; clang run=None md5=None ; ftlc run=0 md5=fa1c53cfad89089136b377113339ff82
  - clang err: `tasks/lib-024/11-11-types-is-pointer-interconvertible-with-class/case.cpp:5:17: error: no member named 'is_pointer_interconvertible_with_class' in namespace 'st`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：[page types/is_pointer_interconvertible_with_class] type trait is_pointer_interconvertible_with_class：首成员 &S::a 为真，第二成员 &S::b 为假；gcc==ftlc cc=0 run=0 输出一致(1 0)；clang 23.1.7 cc=1 因该 clang 无 __builtin_is_pointer_interconvertible_with_class（__has_builtin=0 实测，见 probe_clang_builtin.cpp），libstdc++16 按 __has_builtin 门控 → clang 组合限制，非 ftlc 差异
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-dy4p_cxl
