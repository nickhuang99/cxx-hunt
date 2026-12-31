# 20-io-basic-ios-move-2 — io/basic ios/move

**判定：拒绝**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ios/move.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++11
- **标准命令**：`-std=c++11 -O0`（三方一律）
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=1 ; run_same=n/a
  - ftlc err: `tasks/lib-160/20-io-basic-ios-move-2/case.cpp:8:3: error: call to deleted copy assignment operator of 'std::basic_ios<char>'`
  - gcc err: `tasks/lib-160/20-io-basic-ios-move-2/case.cpp:8:18: error: use of deleted function 'std::basic_ios<_CharT, _Traits>& std::basic_ios<_CharT, _Traits>::operator=(const std::basic_ios<_CharT, _Traits>&) [with _CharT = char;`
  - clang err: `tasks/lib-160/20-io-basic-ios-move-2/case.cpp:8:5: error: overload resolution selected deleted operator '='`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：basic_ios protected move assignment via derived class
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-r1tbt5x1
