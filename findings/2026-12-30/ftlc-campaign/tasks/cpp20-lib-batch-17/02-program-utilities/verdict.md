# 02-program-utilities — Program utilities (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：支持**
- **feature**：Program utilities · **paper**：ISO C++20 [utility.program]（<cstdlib> <csignal> <csetjmp>） · **cxx std**：C++20 · **page**：cppreference `cpp/utility/program`
- **为什么引入**：标准库最基础的进程控制与运行环境接口（终止、退出码、信号、环境变量）——C++20 对其无新成员，但属于 utility 页 C++20 成员表。
- **用例** (`case.cpp`)：atexit 注册两个（验证 LIFO 顺序）、at_quick_exit 一个、signal(SIGINT)+raise、getenv、EXIT_SUCCESS/EXIT_FAILURE、std::exit(0) 切断后续输出。neg_quick_exit_no_atexit.cpp 验证 at_quick_exit 处理器不随 std::exit 运行（空输出）。
- **实测**：三方 cc=0，run_rc=0，md5 b2359571e809a25872e68890c73b668c 一致：`sig=1|env_set=0|exit_succ=1|exit_fail=1|before_exit|atexit2|atexit1|`。neg 文件三方 md5 d41d8cd98f00b204e9800998ecf8427e（空）一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
