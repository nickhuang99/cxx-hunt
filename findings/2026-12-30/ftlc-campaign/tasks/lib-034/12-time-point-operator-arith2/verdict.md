# 12-time-point-operator-arith2 - std::chrono::operator-(time_point, time_point)

**判定：支持**

- **feature**：std::chrono::operator-(time_point, time_point)（N/A）
- **page**：cppreference `en/cpp/chrono/time_point/operator_arith2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/time_point/operator_arith2.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | fc58e8104047 | `20 -20\n` |
| clang | 0 | 0 | fc58e8104047 | `20 -20\n` |
| ftlc | 0 | 0 | fc58e8104047 | `20 -20\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
