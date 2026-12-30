# 06-generator-promise-type-operator-new - std::generator<T>::promise_type::operator new

**判定：DIFF**

- **feature**：std::generator<T>::promise_type::operator new（P2502R2/P2787R0）
- **page**：cppreference `en/cpp/coroutine/generator/promise_type/operator_new.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/coroutine/generator/promise_type/operator_new.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | e367d6d18cd2 | `3\n1\n` |
| clang | 0 | 0 | e367d6d18cd2 | `3\n1\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c6a1-6914-71f2-8f96-807b54244873/findings/2026-12-30/ftlc-campaign/tasks/lib-016/06-generator-promise-type-operator-new/case.cpp:11:13: error: no matching function for call to 'operator new(int)'`
- **三方同输出**：false
- **备注**：allocates coroutine state via default/user-provided allocator; coroutine creation + direct call of operator new(size_t)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
