# 15-p1208r6-source-location — std::source_location (FTM)*

**判定：支持**

- **规范**：P1208R6；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/source_location.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：以默认实参捕获调用点 file/line/column/function，替代 __FILE__/__LINE__ 宏。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**current() 默认实参在 log() 调用点捕获、显式传 current() 为调用行、constexpr current()、file_name()/function_name() 非空、line/column>0；为避免 gcc 与 clang 列号定义差异（gcc 列= 'l' 字母位置，clang= 参数首），只输出 col_pos=1；三方 md5 ac3c95884e24。n15def 默认构造 source_location 三方一致（line=0）。**
- **FTM**：__cpp_lib_source_location=201907L (all 3)
- **依据/备注**：case.cpp: three-way cc=0 run=0 same stdout md5 ac3c95884e24210575f658268cb6a5fb (main_line_ok=1 col_ok=1\na|line=25|col_pos=1|func_nonempty=1|fname_end=p\nb|line=26|col_pos=1|func_nonempty=1|fname_end=)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
