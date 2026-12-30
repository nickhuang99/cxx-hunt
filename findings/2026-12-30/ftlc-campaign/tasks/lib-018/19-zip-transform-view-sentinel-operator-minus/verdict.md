# 19-zip-transform-view-sentinel-operator-minus - zip_transform_view::sentinel::operator-

**判定：支持**

- **feature**：zip_transform_view::sentinel::operator-（P2321R2）
- **page**：cppreference `en/cpp/ranges/zip_transform_view/sentinel/operator-.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/zip_transform_view/sentinel/operator-.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 4d4f4118a780 | `distinct=1 sized=1\nit-se=-3 se-it=3\nafter++ it-se=-2 se-it=2\nbyref=-3\n` |
| clang | 0 | 0 | 4d4f4118a780 | `distinct=1 sized=1\nit-se=-3 se-it=3\nafter++ it-se=-2 se-it=2\nbyref=-3\n` |
| ftlc | 0 | 0 | 4d4f4118a780 | `distinct=1 sized=1\nit-se=-3 se-it=3\nafter++ it-se=-2 se-it=2\nbyref=-3\n` |
- **三方同输出**：true
- **备注**：it-se / se-it on a sized non-common base (vec,BidiNC); 3-way stdout identical
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
