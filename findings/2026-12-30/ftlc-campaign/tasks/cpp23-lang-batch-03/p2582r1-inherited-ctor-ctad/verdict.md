# p2582r1-inherited-ctor-ctad — Class template argument deduction from inherited constructors

**判定：支持(gcc=ftlc; clang 未实现)**

- **规范**：P2582R1（Class template argument deduction from inherited constructors）；cppreference language/ctad.html（inherited constructors 一节）；P2582R1 提案；ISO [over.match.class.deduct]
- **为什么引入**：C++17 的 CTAD 不含继承构造器：`using B<T>::B;` 引入的构造器不生成隐式推导指引；P2582R1 令继承构造器也参与推导（为每个继承构造器生成模板化隐式指引）。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=1 ftlc_cc=0；详见 result.txt 与 cmd.txt
- **依据/备注**：template<class T> struct D : B<T> { using B<T>::B; }; D d(42) 推导 D<int>；gcc 与 ftlc cc=0 输出 md5=24004092546d41788e8b67aa2e1f5b1f（42|3.5）；clang23.1.7 拒（no viable constructor or deduction guide，cppreference clang 栏为空）

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
optional ld: LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
sandbox: mktemp -d /tmp/ftlc-worker-LdyJ5w (中间文件仅在此)
