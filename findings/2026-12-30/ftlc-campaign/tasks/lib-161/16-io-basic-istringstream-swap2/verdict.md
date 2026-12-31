# 16-io-basic-istringstream-swap2 - std::swap(std::basic istringstream)

**判定：支持**

- **feature**：std::swap(std::basic istringstream)
- **page**：cppreference `en/cpp/io/basic istringstream/swap2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_istringstream/swap2.html`
- **标准**：-std=c++11；**why**：C++11 non-member swap for istringstream

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 0cdeb691d2a1 | `x=%d sz=%zu\n` |
| clang | 0 | 0 | 0cdeb691d2a1 | `x=%d sz=%zu\n` |
| ftlc | 0 | 0 | 0cdeb691d2a1 | `x=%d sz=%zu\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
