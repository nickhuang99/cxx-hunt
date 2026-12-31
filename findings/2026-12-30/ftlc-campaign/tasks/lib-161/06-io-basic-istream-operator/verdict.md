# 06-io-basic-istream-operator - std::basic_istream::operator=

**判定：DIFF**

- **feature**：std::basic_istream::operator=
- **page**：cppreference `en/cpp/io/basic istream/operator=.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_istream/operator=.html`
- **标准**：-std=c++11；**why**：C++11 protected move assignment: move assign through a derived streambuf-owning stream (istringstream)

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | 7139ae34001f | `ok=1\n` |
- gcc error: `/home/nick/workspace/01a2cb71-96b7-7a6f-861c-1a3fd23f58d1/findings/2026-12-30/ftlc-campaign/tasks/lib-161/07-io-basic-istream-operator/case.cpp:5:80: error: 'std::basic_istream<_CharT, _Traits>& std::basic_istream<_CharT, _Traits>::operator`
- clang error: `/home/nick/workspace/01a2cb71-96b7-7a6f-861c-1a3fd23f58d1/findings/2026-12-30/ftlc-campaign/tasks/lib-161/07-io-basic-istream-operator/case.cpp:5:71: error: 'operator=' is a protected member of 'std::basic_istream<char>'`
- **三方同输出**：false
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
