# 16-basic_format_arg-handle — basic_format_arg::handle

**判定：支持**

- **规范**：P0645R10；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic format arg/handle.html`；ISO 草案：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（相关条款见下）
- **为什么引入**：见 case.cpp 头注释（每个 case.cpp 首三行写明动机与 cppreference 路径）。
- **用例**：`case.cpp`（穿透性正例：典型用法 + 边界）；反例/边界探针 `n*.cpp`；矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++ 头）：case.cpp: make_format_args 对用户可格式化类型产生 handle alternative，在 formatter 内经 visit_format_arg 识别出 handle 并调用 handle::format(parse_ctx, format_ctx) 把用户 formatter 输出接力写入当前 context（带自定义说明符 ":3"）；越界索引为 monostate、内建 int 为 int；三方 cc=0 run=0 同输出。
- **FTM/备注**：__cpp_lib_format ftlc=201907L vs gcc/clang=202304L 属 known #701，不重报。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-0CbERu
