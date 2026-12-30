# 17-current_zone — current_zone — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::current_zone`（C++20，P0355R7）
- **规范**：ISO 草案 [time.zone.db]/[time.zone.db.access]/8（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：返回本机当前时区指针，等价于 get_tzdb().current_zone()；是默认 zoned_time 与本地时间换算的入口。
- **用例**（`case.cpp`）：case 只断言 ISO 结构性质：get_info(st) 区间含 st、offset==local-sys、to_sys(to_local(sys))==sys、li.result=unique。探针 probe_name.cpp：ftlc name=UTC，gcc/clang name=Asia/Shanghai（/etc/localtime）。
- **实测**：case 三方 cc=0 run=0 md5 0089d444a96252564dad7286077a8f83 一致。
- **依据/备注**：探针差异属 ftlc 文档化 UTC-only 限制（docs/differences.md:97；src/rt/prelude/chrono.hpp:1122 固定返回 UTC），非 DIFF/非 bug。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
