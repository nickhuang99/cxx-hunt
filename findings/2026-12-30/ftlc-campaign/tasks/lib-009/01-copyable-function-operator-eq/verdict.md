# 01-copyable-function-operator-eq - std::copyable_function::operator==

**判定：拒绝**

- **feature**：std::copyable_function::operator==（P2548R6）
- **page**：cppreference `en/cpp/utility/functional/copyable_function/operator==.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/copyable_function/operator==.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-009/01-copyable-function-operator-eq/case.cpp:4:50: error: no match for 'operator==' (operand types are 'std::copyable_function<int()>' an`
- clang error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-009/01-copyable-function-operator-eq/case.cpp:4:50: error: invalid operands to binary expression ('std::copyable_function<int ()>' and 'st`
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-009/01-copyable-function-operator-eq/case.cpp:4:50: error: invalid operands 'std::function<int()>' and 'std::function<int()>' to binary 'o`
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
