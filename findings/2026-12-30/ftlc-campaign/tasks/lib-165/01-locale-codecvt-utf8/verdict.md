# 01-locale-codecvt-utf8 - std::codecvt_utf8

**判定：not_run**

- **feature**：std::codecvt_utf8
- **page**：cppreference `en/cpp/locale/codecvt_utf8.html`
- **标准**：-std=c++11 -O0（三方）
- **原因**：本段 240 页三方实测未在 session 预算内跑完（宿主机 load average > 400，单页三方编译耗时数分钟）；case.cpp 已写好，数值未跑不编造。
