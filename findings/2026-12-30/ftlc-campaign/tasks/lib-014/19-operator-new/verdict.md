# 19-operator-new - operator new

**判定：DIFF**

- **feature**：operator new（N/A）
- **page**：cppreference `en/cpp/memory/new/operator_new.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/new/operator_new.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 4ea704278cc2 | `calls=2 v=16\n` |
| clang | 0 | 0 | 4ea704278cc2 | `calls=2 v=16\n` |
| ftlc | 0 | 0 | 093f1fae1547 | `calls=1 v=16\n` |
- **三方同输出**：false
- **备注**：known #1057 (no new issue)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
