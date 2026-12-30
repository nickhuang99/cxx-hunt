# 20-zoned_traits — zoned_traits — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::zoned_traits`（C++20，P0355R7）
- **规范**：ISO 草案 [time.zone.zonedtraits]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：zoned_time<Duration, TimeZonePtr> 的定制点：主模板为空；const time_zone* 特化提供 default_zone()/locate_zone()。
- **用例**（`case.cpp`）：主模板 is_empty；const time_zone* 特化 default_zone/locate_zone 非空且 *a==*b；用户特化 MyZone（default_zone/locate_zone 被 zoned_traits 分发）；zoned_time<seconds, const time_zone*> 默认构造走 default_zone。
- **实测**：case 三方 cc=0 run=0 md5 8fc74df1fd84248cd2ded9e9387c7160 一致。
- **依据/备注**：default_zone() 必须等于 locate_zone("UTC")（[time.zone.zonedtraits]/2）
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
