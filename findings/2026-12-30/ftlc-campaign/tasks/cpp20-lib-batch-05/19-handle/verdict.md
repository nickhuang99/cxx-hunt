# 19-handle — handle

**判定：支持**

- **规范**：P0645R10；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic format arg/handle.html`；ISO 草案：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（相关条款见下）
- **为什么引入**：见 case.cpp 头注释（每个 case.cpp 首三行写明动机与 cppreference 路径）。
- **用例**：`case.cpp`（穿透性正例：典型用法 + 边界）；反例/边界探针 `n*.cpp`；矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++ 头）：case.cpp: basic_format_arg<format_context>::handle 是 TriviallyCopyable 且 sizeof=16（2 个指针，与 cppreference Data members 一致）、经 make_format_args 走 handle 路径并在 formatter 里调用 handle::format(parse_ctx, format_ctx) 转发输出（含自定义说明符）、非模板用户类型正常格式化；三方 cc=0 run=0 同输出。
- **FTM/备注**：__cpp_lib_format ftlc=201907L vs gcc/clang=202304L 属 known #701，不重报。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-0CbERu
