# 06-hash-basic_stacktrace — std::hash<std::basic_stacktrace>

**判定：DIFF**

- **规范**：P0881R7；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/basic_stacktrace/hash.html`；ISO 草案：`/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **为什么引入**：见 case.cpp 头注释（首三行写明动机、cppreference 路径、ISO 条款）。
- **用例**：`case.cpp`（穿透性正例：典型用法 + 边界/反例）；矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++23 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++ 头）：ftlc rejects-valid: error: std::hash has no specialization for 'std::basic_stacktrace<std::allocator<std::stacktrace_entry>>' ([stacktrace.hash])；gcc/clang cc=0 run=0 输出 default_ctor=1 eq_hash=1 dedup=1 cur_ok=1 (md5 7e5fd068444e7ad32661bfed6bbdfeb9)。repro_min.cpp 1/1/0 → issue-draft.md
- **DIFF 证据**：`repro_min.cpp`（gcc/clang cc=0，ftlc cc=1：error: std::hash has no specialization for 'std::basic_stacktrace<std::allocator<std::stacktrace_entry>>'），`issue-draft.md`（GitHub 查重记录）。
- **FTM/备注**：ftlc 与 gcc/clang 的 FTM 差异属 known #701（43 宏缺失/15 值旧），本行不重复报；FTM 见 result.txt。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-aGFGV5
- **口径**：clang 23.1.7 用 GCC 16.2.0 的 libstdc++ 头（`-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0` 等，brief 指定）；与 SANDBOX.md §4 的 /usr/include/c++/11 口径不同，因 c++11 头缺 C++23 库（会假阴性），本批按 brief 为准并记录。
