# 11-io-basic-istream-basic-istream - std::basic_istream::~basic_istream

**判定：支持**

- **feature**：std::basic_istream::~basic_istream
- **page**：cppreference `en/cpp/io/basic istream/~basic istream.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_istream/~basic_istream.html`
- **标准**：-std=c++11；**why**：destructor does not destroy an unowned streambuf; istringstream destroys its buffer

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | f32497320057 | `start\nend\n` |
| clang | 0 | 0 | f32497320057 | `start\nend\n` |
| ftlc | 0 | 0 | f32497320057 | `start\nend\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
