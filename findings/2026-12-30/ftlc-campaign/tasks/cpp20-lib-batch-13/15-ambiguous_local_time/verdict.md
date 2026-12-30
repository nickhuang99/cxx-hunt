# 15-ambiguous_local_time — ambiguous_local_time — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::ambiguous_local_time`（C++20，P0355R7）
- **规范**：ISO 草案 [time.zone.exception.ambig]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：本地时间在 DST 回退时出现两个 UTC 对应点的异常，what() 文案 likewise 由 ISO 规定。
- **用例**（`case.cpp`）：构造 ambiguous_local_time(local_seconds, local_info)，what() 文本（is ambiguous.  It could be ... UTC or ... UTC，双空格保留）；runtime_error 派生；throw/catch。
- **实测**：case 三方 cc=0 run=0 md5 1527fbf2614606cc148b99903c1ef32b 一致。
- **依据/备注**：ISO 公式里 `ambiguous.  It` 两个空格，ftlc 逐字符复现
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
