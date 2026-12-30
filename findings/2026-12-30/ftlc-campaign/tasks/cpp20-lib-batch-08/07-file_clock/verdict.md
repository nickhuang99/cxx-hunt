# 07-file_clock — std::chrono::file_clock (+file_time) (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::file_clock (+file_time) · **paper**：P1466R3? · **page**：chrono/file_clock
- **规范**：cppreference `cpp/chrono/file_clock.html` + ISO `time.clock.file.overview.html` (epoch unspecified), `time.clock.file.members.html`
- **为什么引入**：引入动机：给 std::filesystem::file_time_type 一个标准 chrono 时钟（与 utc/sys 双向转换）。
- **用例**：`case.cpp` — 三方一致：is_clock_v<file_clock>、file_clock==std::filesystem::file_time_type::clock、from_sys/to_sys 往返恒等、两个时间点的 delta 相同、clock_cast roundtrip。note: from_sys 的绝对值 gcc/clang=-6437664000 而 ftlc=0 —— epoch 标准称 unspecified（[time.clock.file.overview]/1），差固定 6437664000 秒，不是 DIFF；故 case 只比 delta 与 roundtrip。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：dd025d089d71b58efc5bb9d6c292f8a5; dd025d089d71b58efc5bb9d6c292f8a5; dd025d089d71b58efc5bb9d6c292f8a5
- **DIFF 探针**：无。
- **note（非 DIFF）**：file_clock epoch 标准明说 unspecified（[time.clock.file.overview]/1）；gcc/clang 的 from_sys(1970) 得 -6437664000（以 1970 为起点偏移），ftlc 得 0（以 1970 为起点），差恒为 6437664000 秒，roundtrip 与 delta 三方一致。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
