# 07-p0645r10-format — Text formatting (FTM)*

**判定：支持**

- **规范**：P0645R10；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/format.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：类型安全的 {} 替换格式化 + 对齐/宽度/精度/进制说明符。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**case.cpp：std::format 基本替换、对齐/填充/宽度/零填充、x/X/o/b/#x、+ / 精度 / e / g、字面量 {{}}、动态宽度、formatted_size、format_to_n 截断；vformat 运行时格式串格式错误与参数不足抛 format_error；三方 md5 df5caabcfc36。负向 n07neg `std::format("{:d}", 3.5)` 三方同拒 cc=1。**
- **FTM**：__cpp_lib_format ftlc=201907L vs gcc=202304L → 值旧属 known #701，功能实测正常，不重报
- **依据/备注**：case.cpp: three-way cc=0 run=0 same stdout md5 df5caabcfc362a6ccd9888b1e12d9c2e (a=42 str 3.5\nb=[    7] [7    ] [  7  ] [00007]\nc=ff FF 10 101 0xff\nd=+3.142 1.234560e+04 0.0001\ne={literal}   x\nf=6)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
