// P2186R2: Removing Garbage Collection Support (C++23)
// Why: the C++98 GC API (std::declare_reachable, std::get_pointer_safety,
// std::pointer_safety, std::declare_no_pointers, ...) was never implemented by
// any mainstream runtime and had no real semantics; C++23 removes it from
// <memory>. This file is the positive probe: ordinary <memory> facilities in
// C++23 still work; the removed names are probed in ext_gc_removed.cpp.
#include <cstdio>
#include <memory>

struct Obj {
    int v;
    Obj(int x) : v(x) {}
    ~Obj() { std::printf("dtor %d\n", v); }
};

int main() {
    auto up = std::make_unique<Obj>(1);
    auto sp = std::make_shared<Obj>(2);
    std::weak_ptr<Obj> wp = sp;
    std::printf("up=%d sp=%d wp_use=%ld expired=%d\n",
                up->v, sp->v, (long)wp.use_count(), (int)wp.expired());
    sp.reset();
    std::printf("expired_after_reset=%d\n", (int)wp.expired());
    return 0;
}
