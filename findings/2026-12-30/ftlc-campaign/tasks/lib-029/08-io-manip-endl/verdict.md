# 08-io-manip-endl - std::endl

**判定：支持**

- **feature**：std::endl（N4861）
- **page**：cppreference `en/cpp/io/manip/endl.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/endl.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 257562ad54a9 | `size=3 nl=1 last=1\n` |
| clang | 0 | 0 | 257562ad54a9 | `size=3 nl=1 last=1\n` |
| ftlc | 0 | 0 | 257562ad54a9 | `size=3 nl=1 last=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
