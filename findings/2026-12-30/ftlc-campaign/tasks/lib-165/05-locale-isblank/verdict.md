# 05-locale-isblank - std::isblank (locale-aware)

**判定：not_run**

- **feature**：std::isblank (locale-aware)
- **page**：cppreference `en/cpp/locale/isblank.html`
- **标准**：-std=c++11 -O0（三方）
- **原因**：本段 240 页三方实测未在 session 预算内跑完（宿主机 load average > 400，单页三方编译耗时数分钟）；case.cpp 已写好，数值未跑不编造。
