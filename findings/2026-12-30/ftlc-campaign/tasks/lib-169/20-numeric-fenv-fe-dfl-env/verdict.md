# 20-numeric-fenv-fe-dfl-env - FE_DFL_ENV

**判定：not_run**

- **feature**：FE_DFL_ENV
- **page**：cppreference `en/cpp/numeric/fenv/FE_DFL_ENV.html`
- **标准**：-std=c++11 -O0（三方）
- **原因**：本段 240 页三方实测未在 session 预算内跑完（宿主机 load average > 400，单页三方编译耗时数分钟）；case.cpp 已写好，数值未跑不编造。
