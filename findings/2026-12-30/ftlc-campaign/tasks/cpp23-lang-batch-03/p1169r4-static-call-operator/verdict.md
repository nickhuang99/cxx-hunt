# p1169r4-static-call-operator — static operator() (FTM)*

**判定：支持**

- **规范**：P1169R4（static operator() (FTM)*）；cppreference language/member_functions.html §Static member functions / language/lambda.html（无捕获 lambda 的 static operator()）
- **为什么引入**：lambda 的闭包类型可以无捕获（C++20 无捕获 lambda 无状态），但函数对象要有 operator() 而非静态函数无法用于无状态可调用对象；P1169R4 允许无捕获 lambda 和普通类声明 static operator()，减少捕获/对象开销。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；详见 result.txt 与 cmd.txt
- **依据/备注**：struct F { static int operator()(int); }，F{}(21) 与 f(21) 都调静态 operator()；三方 cc=0 输出 md5=8fc89a45ff5174b7cccc76728a6093af 相同（42 42）；FTM __cpp_static_call_operator=202207L 三方相同

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
optional ld: LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
sandbox: mktemp -d /tmp/ftlc-worker-LdyJ5w (中间文件仅在此)
