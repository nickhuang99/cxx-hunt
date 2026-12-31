# 16-regex-traits — regex/regex traits

**判定：拒绝**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/regex/regex_traits.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++11
- **标准命令**：`-std=c++11 -O0`（三方一律）
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=1 ; run_same=n/a
  - ftlc err: `tasks/lib-184/16-regex-traits/case.cpp:6:75: error: no member function named 'equivalent' in 'std::regex_traits<char>'`
  - gcc err: `tasks/lib-184/16-regex-traits/case.cpp:6:75: error: 'class std::__cxx11::regex_traits<char>' has no member named 'equivalent'`
  - clang err: `tasks/lib-184/16-regex-traits/case.cpp:6:75: error: no member named 'equivalent' in 'std::regex_traits<char>'`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：regex_traits<char> length / equivalent / translate
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-8wmj147w
