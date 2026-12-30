// std::shared_ptr::operator* (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/shared_ptr/operator*.html (本地镜像缺页，按页面主题)
#include <memory>
#include <cstdio>
struct S { int v; };
int main(){ auto p = std::make_shared<S>(S{7}); printf("%d %d\n", (*p).v, p->v); return 0; }
