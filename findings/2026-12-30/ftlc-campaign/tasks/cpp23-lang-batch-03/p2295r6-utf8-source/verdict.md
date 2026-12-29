# p2295r6-utf8-source — Support for UTF-8 as a portable source file encoding

**判定：支持**

- **规范**：P2295R6（Support for UTF-8 as a portable source file encoding）；cppreference language/translation_phases.html（源字符集/UTF-8）、language/string_literal.html；ISO [lex.phases]、[lex.charset]
- **为什么引入**：C++23 要求编译器把源文件按 UTF-8 解码（除实现已支持的 locale 编码外），BOM 必须被识别并忽略，使 UTF-8 成为可移植源文件编码。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；详见 result.txt 与 cmd.txt
- **依据/备注**：带 UTF-8 BOM 的源文件 + UTF-8 标识符 é + 中文字符串字面量；三方 cc=0 输出 md5=cb6178943c17c0dc32ee6f398c4184e1（2|中文）相同；附非法 UTF-8 字节（注释内 0xFF 0xFE）三方均 cc=0（只是 warning 级），字符串里的非法字节三方也 cc=0

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
optional ld: LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
sandbox: mktemp -d /tmp/ftlc-worker-LdyJ5w (中间文件仅在此)
