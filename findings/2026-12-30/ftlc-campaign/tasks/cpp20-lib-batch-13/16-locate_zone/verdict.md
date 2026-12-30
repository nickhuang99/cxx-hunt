# 16-locate_zone — locate_zone — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::locate_zone`（C++20，P0355R7）
- **规范**：ISO 草案 [time.zone.db.access]/5-7 + [time.zone.db.tzdb]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：按名字（IANA 名或 link 名）查时区，是 zoned_time 字符串构造的基础；名字不存在抛 runtime_error。
- **用例**（`case.cpp`）：locate_zone("UTC")/("Etc/UTC") 非空且 *a==*b；current_zone() 非空；不存在的名字抛 runtime_error（bad_throws=1）。探针 probe_name.cpp：name() 返回 "UTC"(ftlc) vs "Etc/UTC"(gcc/clang)，异常文本不同。
- **实测**：case 三方 cc=0 run=0 md5 acc86a4d34141c8e1d3546b1eb9e1657 一致。
- **依据/备注**：探针差异属实现自由（ISO 未规定 UTC 必须解引用为 Etc/UTC、未规定异常文本），非 DIFF；非 UTC zone 抛错属 ftlc 文档化 UTC-only 限制（18 号探针）。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
