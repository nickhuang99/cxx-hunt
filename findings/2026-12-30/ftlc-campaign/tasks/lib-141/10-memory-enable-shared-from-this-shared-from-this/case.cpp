#include <memory>
#include <cstdio>
struct S : std::enable_shared_from_this<S> { int v = 9; };
int main() {
    auto p = std::make_shared<S>();
    auto q = p->shared_from_this();
    std::printf("same=%d use=%d v=%d\n", (int)(p == q), (int)p.use_count(), q->v);
    return 0;
}
