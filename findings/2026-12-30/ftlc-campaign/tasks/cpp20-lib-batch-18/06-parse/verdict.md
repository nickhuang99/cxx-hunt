# 06-parse — parse — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::parse`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/parse`；规范：ISO [time.parse]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/parse.html
- **为什么引入**：把 8 个 parse 重载做成 stream manipulator，经 ADL 调 from_stream，按格式串解析 chrono 对象。
- **用例**（`case.cpp`）：(1)(2) C 串/string fmt sys_time；(4) abbrev；(5) minutes offset；(7) abbrev+offset；year_month_day/month_day/duration；非法日期(2024-02-31)与不匹配输入 → failbit 且目标不变；返回原流引用。
- **实测**：case.cpp 三方 cc=0 run=0 md5 76eb8516b78067e1d8ad64d34e75dbf1 一致（`sys=0,1709642096|str=0,1709642096|ab=0,Zulu|off=0,60,1709636400|both=0,60,CET,1709636400|ymd=0,2024,2,3|md=0,1|dur=0,45296|bad=1,123|nope=1,123|ret=1|`）。
- **依据/备注**：已知 open issue（#751 %c、#752 %S 小数点、#753 宽度、#768 名称后随字母、#775 %z 符号、#776 多余字段、#778 %U/%W、#742 负数年）在本 case 的路径上未触发；这些是既有申报，不重报。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
