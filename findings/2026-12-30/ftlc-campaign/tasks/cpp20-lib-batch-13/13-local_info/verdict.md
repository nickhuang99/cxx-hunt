# 13-local_info — local_info — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::local_info`（C++20，P0355R7）
- **规范**：ISO 草案 [time.zone.info.local]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：一次 local_time 到 sys_time 转换结果的描述：unique(0)/nonexistent(1)/ambiguous(2)，first/second 两个 sys_info。
- **用例**（`case.cpp`）：三个常量 static_assert；result/first/second 类型；fill 后打印；unique 时 second 零初始化断言。
- **实测**：case 三方 cc=0 run=0 md5 d582562a2d91b17f447fff4558ba4643 一致。
- **依据/备注**：—
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
