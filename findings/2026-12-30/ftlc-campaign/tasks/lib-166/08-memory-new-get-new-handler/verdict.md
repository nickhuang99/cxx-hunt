# 08-memory-new-get-new-handler - std::get_new_handler / std::set_new_handler

**判定：not_run**

- **feature**：std::get_new_handler / std::set_new_handler
- **page**：cppreference `en/cpp/memory/new/get_new_handler.html`
- **标准**：-std=c++11 -O0（三方）
- **原因**：本段 240 页三方实测未在 session 预算内跑完（宿主机 load average > 400，单页三方编译耗时数分钟）；case.cpp 已写好，数值未跑不编造。
