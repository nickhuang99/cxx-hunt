# 10-multibyte-mbrtoc8 — string/multibyte/mbrtoc8

**判定：DIFF**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/multibyte/mbrtoc8.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++20 P0482R6
- **标准命令**：`-std=c++20 -O0`（三方一律）
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=0 ; run_same=n/a
  - gcc err: `tasks/lib-136/10-multibyte-mbrtoc8/case.cpp:7:19: error: 'mbrtoc8' is not a member of 'std'; did you mean 'mbrtowc'?`
  - clang err: `tasks/lib-136/10-multibyte-mbrtoc8/case.cpp:7:19: error: no member named 'mbrtoc8' in namespace 'std'`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：mbrtoc8 decodes ASCII to char8_t
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-zw94axfl
