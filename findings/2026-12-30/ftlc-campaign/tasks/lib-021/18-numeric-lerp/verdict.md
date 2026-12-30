# 18-numeric-lerp - std::lerp

**判定：支持**

- **feature**：std::lerp（P0811R3）
- **page**：cppreference `en/cpp/numeric/lerp.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/lerp.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | e2fc7afee879 | `2.00 1.00 3.00 4.00\n2.00 0.00\n` |
| clang | 0 | 0 | e2fc7afee879 | `2.00 1.00 3.00 4.00\n2.00 0.00\n` |
| ftlc | 0 | 0 | e2fc7afee879 | `2.00 1.00 3.00 4.00\n2.00 0.00\n` |
- **三方同输出**：true
- **备注**：double/float lerp at t=0,0.5,1; t=0.25; float overload
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
