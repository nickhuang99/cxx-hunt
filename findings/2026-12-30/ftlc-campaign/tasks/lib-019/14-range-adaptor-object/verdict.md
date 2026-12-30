# 14-range-adaptor-object - RangeAdaptorObject (calls on const/moved adaptor objects are equivalent; bound closure)

**判定：支持**

- **feature**：RangeAdaptorObject (calls on const/moved adaptor objects are equivalent; bound closure)（P0896R4）
- **page**：cppreference `en/cpp/named_req/RangeAdaptorObject.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/RangeAdaptorObject.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 1df81f318604 | `30 30 30 30\n1 9 25 \n` |
| clang | 0 | 0 | 1df81f318604 | `30 30 30 30\n1 9 25 \n` |
| ftlc | 0 | 0 | 1df81f318604 | `30 30 30 30\n1 9 25 \n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
