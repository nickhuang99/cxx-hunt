# 18-time_zone — time_zone — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::time_zone`（C++20，P0355R7）
- **规范**：ISO 草案 [time.zone.timezone] / [time.zone.members]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：时区类型：name()、get_info(sys/local)、to_sys/to_local、==。所有 tzdb 查询的返回值类型。
- **用例**（`case.cpp`）：case：locate_zone("UTC") 上 get_info offset=0 save=0 abbrev=UTC、区间包含 st、to_sys/to_local=86400、local get_info result=0、跨 alias ==。探针 probe_nonutc.cpp：America/New_York 下 gcc/clang 正常（EDT -14400），ftlc 抛 "FTLC does not support time zones other than UTC"。
- **实测**：case 三方 cc=0 run=0 md5 86c8da09fe7e0151afbd778988b491d4 一致；探针见 result.txt。
- **依据/备注**：非 UTC zone 拒绝是 ftlc 明确文档化限制（chrono.hpp:1126 throw；docs/differences.md:97），判 ftlc-unsupported 一族但不报 issue；UTC 路径行为正确。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
