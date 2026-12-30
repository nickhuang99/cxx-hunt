# 06-gps_clock — std::chrono::gps_clock (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::gps_clock · **paper**：P1466R3? · **page**：chrono/gps_clock
- **规范**：cppreference `cpp/chrono/gps_clock.html` + ISO `time.clock.gps.*`
- **为什么引入**：引入动机：GPS 时（无闰秒、恒落后 TAI 19 秒）作为 Clock。
- **用例**：`case.cpp` — 三方一致：from_utc/to_utc 往返、gps-tai 恒差 -19 秒、2018-01-01 的 gps-utc 偏移、gps epoch 1980-01-06 处值 0。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：2ab8343bbd8ccdf9854ab601f031d5b5; 2ab8343bbd8ccdf9854ab601f031d5b5; 2ab8343bbd8ccdf9854ab601f031d5b5
- **DIFF 探针**：无。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
