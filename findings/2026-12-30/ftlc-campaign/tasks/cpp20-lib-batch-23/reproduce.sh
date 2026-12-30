#!/usr/bin/env bash
# cpp20-lib-batch-23 复跑脚本：重新编译并运行 20 个 case.cpp（三方，-std=c++20 -O0），
# 写回 <slug>/result.txt 与 <slug>/cmd.txt，并生成 verdict.md / batch-result.tsv。
# 所有中间文件落在 mktemp 沙盒，不在本目录留任何产物（除上述文本落盘）。
set -eu
cd "$(dirname "$0")"
python3 run_batch.py "$@"
python3 gen_verdicts.py
