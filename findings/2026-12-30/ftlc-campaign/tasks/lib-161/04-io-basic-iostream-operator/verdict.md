# 04-io-basic-iostream-operator - std::basic_iostream::operator=

**判定：DIFF**

- **feature**：std::basic_iostream::operator=
- **page**：cppreference `en/cpp/io/basic iostream/operator=.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_iostream/operator=.html`
- **标准**：-std=c++11；**why**：C++11 protected move assignment of basic_iostream via stringstream derived

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | 7139ae34001f | `ok=1\n` |
- gcc error: `/home/nick/workspace/01a2cb71-96b7-7a6f-861c-1a3fd23f58d1/findings/2026-12-30/ftlc-campaign/tasks/lib-161/04-io-basic-iostream-operator/case.cpp:5:82: error: 'std::basic_iostream<_CharT, _Traits>& std::basic_iostream<_CharT, _Traits>::opera`
- clang error: `/home/nick/workspace/01a2cb71-96b7-7a6f-861c-1a3fd23f58d1/findings/2026-12-30/ftlc-campaign/tasks/lib-161/04-io-basic-iostream-operator/case.cpp:5:73: error: 'operator=' is a protected member of 'std::basic_iostream<char>'`
- **三方同输出**：false
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang 22.1.8（gcc16 头）/ `FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
