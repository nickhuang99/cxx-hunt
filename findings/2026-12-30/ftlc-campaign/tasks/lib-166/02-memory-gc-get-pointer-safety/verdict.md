# 02-memory-gc-get-pointer-safety - std::get_pointer_safety

**判定：not_run**

- **feature**：std::get_pointer_safety
- **page**：cppreference `en/cpp/memory/gc/get_pointer_safety.html`
- **标准**：-std=c++11 -O0（三方）
- **原因**：本段 240 页三方实测未在 session 预算内跑完（宿主机 load average > 400，单页三方编译耗时数分钟）；case.cpp 已写好，数值未跑不编造。
