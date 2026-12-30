# 08-p0660r10-stop-token-jthread — std::stop_token and std::jthread (FTM)*

**判定：支持**

- **规范**：P0660R10；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/jthread.html ; thread/stop_token.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：协作式取消令牌 stop_token/stop_source/stop_callback 与析构自动 request_stop+join 的 jthread。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**stop_source request_stop 幂等、已请求后构造 stop_callback 立即执行、jthread 注入 stop_token 循环至中止并自动 join、不带 token 的 jthread + join()、默认 stop_token stop_possible=false、stop_token 相等；三方 md5 9a30f43bc597。注意初始版本曾出现 gcc/clang 求值顺序差异（printf 实参内调用 request_stop），已改为先求值再打印——非编译器缺陷。n08neg 默认 stop_token 三方一致。**
- **FTM**：__cpp_lib_jthread=201911L (all 3)
- **依据/备注**：case.cpp: three-way cc=0 run=0 same stdout md5 9a30f43bc5970d80ec2e99f2117f5ab3 (init=0 1\nafter=1 1 0\ncb=1\nj1 joinable=1\nj_ran=1\nv=7 joinable=0\nnone=0 0 eq=1\n)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
