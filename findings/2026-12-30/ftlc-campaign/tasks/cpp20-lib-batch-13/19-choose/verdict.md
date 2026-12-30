# 19-choose — choose — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::choose`（C++20，P0355R7）
- **规范**：ISO 草案 [time.zone.timezone] / [time.zone.choose]（C++20 P0355R7）（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：枚举 choose::earliest/latest，用于 to_sys(local_time, choose) 在歧义时刻选取早/晚的 UTC 点。
- **用例**（`case.cpp`）：枚举值 0/1 与 !=；UTC zone 下 to_sys(local, earliest)==to_sys(local)==to_sys(local, latest)（单义时一致）。
- **实测**：case 三方 cc=0 run=0 md5 ee7acc9dec3bec1e76e2e1bae0508ef2 一致。
- **依据/备注**：ISO 未规定枚举的底层值，static_assert 取 0/1 与 libstdc++/ftlc 一致（两者实际都按声明顺序）
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
