# 12-p1035r7-input-range-adaptors — Input range adaptors

**判定：支持**

- **规范**：P1035R7；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/istream_view.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：std::views::istream<T> / basic_istream_view 把 istream 当惰性输入 range。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**views::istream<int>(in) | views::take(3) 读取前 3 个、流剩余 50、views::istream<std::string> 读 token、basic_istream_view<int,char> 直接使用、空流 0 元素；三方 md5 f5abb41e3148。n12neg 构造 views::istream 三方一致。**
- **FTM**：无独立宏（P1035R7 无专属 FTM；__cpp_lib_ranges ftlc=201911L vs gcc/clang=202110L → 值旧属 known #701）
- **依据/备注**：case.cpp: three-way cc=0 run=0 same stdout md5 f5abb41e31482f4db94a54ad92f4e768 (take=3 10 20 30\nrest=50\nwords=3 alpha beta gamma\nfirst=1\nempty_cnt=0\n)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
