# p1467r9-extended-float — Requirements for optional extended floating-point types

**判定：支持(gcc=ftlc; clang 未实现)**

- **规范**：P1467R9（Requirements for optional extended floating-point types）；cppreference language/types.html / language/floating_literal.html（extended floating-point types）；ISO [basic.extended.fp]、[support.limits]
- **为什么引入**：C++23 引入可选扩展浮点类型：std::float16_t/float32_t/float64_t/float128_t/bfloat16_t 及字面量后缀 f16/f32/...，让不同平台的扩展浮点有一致名字与要求（[basic.extended.fp]）。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=1 ftlc_cc=0；详见 result.txt 与 cmd.txt
- **依据/备注**：case.cpp：<stdfloat> 的 std::float32_t/float64_t；gcc 与 ftlc 都 cc=0 输出 md5=287be6be0b9a9f67006ae767f78e52a5（4 8），FTM __STDCPP_FLOAT16/32/64/128_T__、__STDCPP_BFLOAT16_T__ 三方探针下 ftlc/gcc 均定义；clang23.1.7 无 <stdfloat> 头（fatal error: 'stdfloat' file not found）→ 无法对照；extra 用例（float16_t/float128_t 及 sizeof）ftlc=gcc 输出 aa8248c97ed44c2e3b813e35de40b984（half ok 2|quad ok 16|done）

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
optional ld: LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
sandbox: mktemp -d /tmp/ftlc-worker-LdyJ5w (中间文件仅在此)
