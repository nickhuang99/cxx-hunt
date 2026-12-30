# 10-tzdb_list — tzdb_list — `-std=c++20 -O0`

**判定：ftlc-unsupported**

- **feature**：`std::chrono::tzdb_list`（C++20，P0355R7）
- **规范**：ISO 草案 [time.zone.db.list]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：tzdb_list 是 tzdb 的单例链表（新库从 front 压入），支持程序运行期更新时区库。
- **用例**（`case.cpp`）：get_tzdb_list().front()、begin/cbegin、元素计数；gcc/clang cc=0 run=0：`front_matches_get=1 ver_nonempty=1~begin_is_front=1 cend_ge_begin=1~count_ge1=1~`。
- **实测**：ftlc cc=1：`FTLC does not support a time-zone database (time zones other than UTC)`（get_tzdb_list 在 unsupported 表）。
- **依据/备注**：文档化限制（无 tzdb 即无 tzdb_list），不报 issue。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
