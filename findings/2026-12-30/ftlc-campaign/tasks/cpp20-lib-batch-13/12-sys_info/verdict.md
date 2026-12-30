# 12-sys_info — sys_info — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::sys_info`（C++20，P0355R7）
- **规范**：ISO 草案 [time.zone.info.sys]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：一次时区偏移信息的低层描述（begin/end 区间、offset、save、abbrev），供 local<->sys 转换。
- **用例**（`case.cpp`）：5 个字段的精确类型 static_assert（sys_seconds/sys_seconds/seconds/minutes/std::string）；聚合构造；语义 offset = local - sys、st∈[begin,end)；inrange=1 local=5600。
- **实测**：case 三方 cc=0 run=0 md5 958655a304e51c82253e2c41c785c141 一致。
- **依据/备注**：仅数据结构 + 语义自洽；真实 tzdb 路径的 sys_info 见 09/16/18（ftlc 只 UTC）
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
