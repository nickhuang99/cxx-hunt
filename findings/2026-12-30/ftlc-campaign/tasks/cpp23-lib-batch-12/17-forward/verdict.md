# 17-forward — forward

**判定：DIFF**

- **规范**：N4950 [forward]；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/forward.html`；ISO 草案：`/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **为什么引入**：见 case.cpp 头注释（首三行写明动机、cppreference 路径、ISO 条款）。
- **用例**：`case.cpp`（穿透性正例：典型用法 + 边界/反例）；矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++23 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++ 头）：ftlc rejects-valid in unevaluated context: std::forward<const int&>(ci) 的 decltype 是 const int 而非 const int&（static_assert is_same_v 失败）；gcc/clang cc=0。正例 case.cpp 三方一致 md5 0ed86d3349ca490e89226309c78841ac；repro_min.cpp 1/1/0；源码定位 sema_library.cpp:4042 std_move_call/finish_move lvalue_fwd 分支（unevaluated 且 fwd_cv 非 const 对象才 deref）→ issue-draft.md
- **DIFF 证据**：`repro_min.cpp`（gcc/clang cc=0，ftlc cc=1：static assertion failed: is_same_v<decltype(std::forward<const int&>(ci)), const int&> == false (ftlc 给 const int)），`issue-draft.md`（GitHub 查重记录）。
- **FTM/备注**：ftlc 与 gcc/clang 的 FTM 差异属 known #701（43 宏缺失/15 值旧），本行不重复报；FTM 见 result.txt。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-aGFGV5
- **口径**：clang 23.1.7 用 GCC 16.2.0 的 libstdc++ 头（`-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0` 等，brief 指定）；与 SANDBOX.md §4 的 /usr/include/c++/11 口径不同，因 c++11 头缺 C++23 库（会假阴性），本批按 brief 为准并记录。
