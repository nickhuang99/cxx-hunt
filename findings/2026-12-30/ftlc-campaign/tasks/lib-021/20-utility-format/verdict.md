# 20-utility-format - std::format / std::format_error / std::format_to_n / std::vformat (<format>)

**判定：支持**

- **feature**：std::format / std::format_error / std::format_to_n / std::vformat (<format>)（P0645R10）
- **page**：cppreference `en/cpp/utility/format.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | bd14dc4381b3 | `x-3.14-0007\nbcabc\nformat_error\n6 4\n` |
| clang | 0 | 0 | bd14dc4381b3 | `x-3.14-0007\nbcabc\nformat_error\n6 4\n` |
| ftlc | 0 | 0 | bd14dc4381b3 | `x-3.14-0007\nbcabc\nformat_error\n6 4\n` |
- **三方同输出**：true
- **备注**：format('{}-{:.2f}-{:04d}'); positional '{1}{0}{1}'; runtime std::vformat with too few args -> std::format_error; format_to_n truncation size
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
