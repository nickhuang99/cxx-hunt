# 11-tzdb_functions — get_tzdb / get_tzdb_list / reload_tzdb / remote_version — `-std=c++20 -O0`

**判定：ftlc-unsupported**

- **feature**：`std::chrono::get_tzdb / get_tzdb_list / reload_tzdb / remote_version`（C++20，P0355R7）
- **规范**：ISO 草案 [time.zone.db.access] / [time.zone.db.remote]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：四个命名空间函数访问/刷新时区数据库：get_tzdb()->list.front()、remote_version() 比较本地远端版本、reload_tzdb() 推入新库。
- **用例**（`case.cpp`）：gcc/clang cc=0 run=0：`same_ref=1~remote_nonempty=1~reload_is_front=1~ver_nonempty=1~`。
- **实测**：ftlc cc=1：`FTLC does not support a time-zone database (time zones other than UTC)`（get_tzdb 在 unsupported 表，src/front/unsupported.cpp:31-32）。
- **依据/备注**：文档化限制，不报 issue。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
