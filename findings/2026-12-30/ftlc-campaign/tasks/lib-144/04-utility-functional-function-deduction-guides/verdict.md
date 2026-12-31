# 04-utility-functional-function-deduction-guides - std::function deduction guides

**判定：支持**

- **feature**：std::function deduction guides（P0433R2）
- **page**：cppreference `en/cpp/utility/functional/function/deduction guides.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/function/deduction guides.html`
- **标准**：-std=c++17

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | cebb346ef45b | `f=6 h=2 is_fn=1\n` |
| clang | 0 | 0 | cebb346ef45b | `f=6 h=2 is_fn=1\n` |
| ftlc | 0 | 0 | cebb346ef45b | `f=6 h=2 is_fn=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
