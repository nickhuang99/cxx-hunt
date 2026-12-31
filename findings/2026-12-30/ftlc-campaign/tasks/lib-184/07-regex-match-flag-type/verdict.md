# 07-regex-match-flag-type — regex/match flag type

**判定：支持**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/regex/match_flag_type.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++11
- **标准命令**：`-std=c++11 -O0`（三方一律）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=2a4e6f6d262c2871861ead88b5283c4d ; clang run=0 md5=2a4e6f6d262c2871861ead88b5283c4d ; ftlc run=0 md5=2a4e6f6d262c2871861ead88b5283c4d
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：match_flag_type match_not_bol
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-8wmj147w
