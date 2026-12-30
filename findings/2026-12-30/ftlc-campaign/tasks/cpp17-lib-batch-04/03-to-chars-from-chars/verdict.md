# 03-to-chars-from-chars

## 判定

**支持**

## 为什么引入（why）

P0067R5 提供 std::to_chars/from_chars（无 locale、无分配、不依赖 <iostream> 的整数与浮点文本转换，动机是性能与 locale 无关的确定性格式）。

## 文档（本地 cppreference 镜像）

cppreference: utility/to_chars.html, utility/from_chars.html（CP root: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）

## 实测

case.cpp: 整数 16/2/10 进制 to_chars、-42、溢出 value_too_large(75)、from_chars 整数/浮点、double to_chars 最短往返 3.141592653589793、from_chars 11->22 非法；probe_float_and_edges.cpp: fixed(2位)/scientific/general/inf/nan、1e400 out_of_range(34)、+12 invalid_argument(22)、空区间 invalid_argument(22)、from_chars 十六进制浮点。三方输出逐字节一致 md5 0899506c77a71ceb616122cc0910e954 与 c17102d074dac2b30c34f884c8c33504。FTM: __cpp_lib_to_chars=201611L 三方一致。注：to_chars base=1/37 在 libstdc++16 触发断言 abort，已从探针剔除。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒。
