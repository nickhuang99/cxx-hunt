# 14-nonexistent_local_time — nonexistent_local_time — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::nonexistent_local_time`（C++20，P0355R7）
- **规范**：ISO 草案 [time.zone.exception.nonexist]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：本地时间落入 DST 缺口时抛出的异常，what() 文案由 ISO 规定的 ostringstream 公式生成。
- **用例**（`case.cpp`）：构造 nonexistent_local_time(local_seconds, local_info) 并打印 what()（gap between ... UTC 三段）；dynamic_cast 到 runtime_error；throw/catch。
- **实测**：case 三方 cc=0 run=0 md5 d0c12b7efb39c37545ee845ef961502a 一致——ftlc 的 __ftl_nonexistent_msg 与 ISO 公式逐字符一致。
- **依据/备注**：what() 文本逐字符比对由 md5 一致性保证
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
