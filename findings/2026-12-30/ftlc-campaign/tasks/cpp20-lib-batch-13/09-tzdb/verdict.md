# 09-tzdb — tzdb — `-std=c++20 -O0`

**判定：ftlc-unsupported**

- **feature**：`std::chrono::tzdb`（C++20，P0355R7）
- **规范**：ISO 草案 [time.zone.db.tzdb]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：tzdb 是整份 IANA 时区数据库的内存快照（version/zones/links/leap_seconds + locate_zone/current_zone）。
- **用例**（`case.cpp`）：get_tzdb()：version/zones/links 非空、db.locate_zone("UTC")、db.current_zone()、不存在的名字抛 runtime_error。gcc/clang cc=0 run=0：`version_nonempty=1 zones_nonempty=1 links_nonempty=1~z=Etc/UTC~cz_nonnull=1~bad=throws~`。
- **实测**：ftlc cc=1：`error: FTLC does not support a time-zone database (time zones other than UTC)`（src/front/unsupported.cpp:31 的 unsupported 表按名拒绝 `tzdb`）。
- **依据/备注**：区分「ftlc 自身声明不支持」（ftlc-unsupported，文档化限制 docs/differences.md:97，不重复开 issue；batch-01 #16 已记同一族）与「行为不一致」（DIFF，本次无）。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
