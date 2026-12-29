# p2589r1-static-subscript — static operator[] (FTM)*

**判定：支持**

- **规范**：P2589R1（static operator[] (FTM)*）；cppreference language/operator_member_access.html / language/member_functions.html；P2589R1；ISO [over.sub]
- **为什么引入**：P2589R1 补上 P1169R4 的对称缺口：允许 static operator[]（静态中括号下标），使无状态可调用对象也能用下标语法。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；详见 result.txt 与 cmd.txt
- **依据/备注**：struct A { static const char* operator[](int); }; A{}[0] 与 A::operator[](1)；三方 cc=0 输出 md5=01b2bf9b8733b9dffd77e045365cfe6b（zero other）相同；注：__cpp_multidimensional_subscript ftlc=202110L vs gcc/clang=202211L（#701 类）

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
optional ld: LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
sandbox: mktemp -d /tmp/ftlc-worker-LdyJ5w (中间文件仅在此)
