#include <memory>
#include <cstdio>
struct S : std::enable_shared_from_this<S> {
    int val() { return 7; }
};
int main() {
    std::shared_ptr<S> p(new S);
    std::shared_ptr<S> q = p->shared_from_this();
    std::printf("use=%ld same=%d\n", (long)q.use_count(), (int)(q.get() == p.get()));
    return 0;
}
