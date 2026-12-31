# 19-io-basic-ios-move-1 — io/basic ios/move

**判定：拒绝**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ios/move.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++11
- **标准命令**：`-std=c++11 -O0`（三方一律）
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=1 ; run_same=n/a
  - ftlc err: `tasks/lib-160/19-io-basic-ios-move-1/case.cpp:7:12: error: call to deleted copy constructor of 'std::ios'`
  - gcc err: `tasks/lib-160/19-io-basic-ios-move-1/case.cpp:7:27: error: use of deleted function 'std::basic_ios<_CharT, _Traits>::basic_ios(const std::basic_ios<_CharT, _Traits>&) [with _CharT = char; _Traits = std::char_traits<char>`
  - clang err: `tasks/lib-160/19-io-basic-ios-move-1/case.cpp:7:12: error: call to deleted constructor of 'std::ios' (aka 'basic_ios<char>')`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：basic_ios is not move-constructible (deleted copy ctor), move-assign only
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-r1tbt5x1
