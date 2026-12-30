// P0033R1 — std::enable_shared_from_this::weak_from_this (C++17)
#include <memory>
#include <cstdio>

struct Node : std::enable_shared_from_this<Node> {
    int v;
    explicit Node(int x) : v(x) {}
};

int main() {
    auto p = std::make_shared<Node>(7);
    std::weak_ptr<Node> w = p->weak_from_this();
    int alive = !w.expired();
    long cnt = w.use_count();
    {
        auto s = w.lock();
        std::printf("%d %ld %d\n", alive, cnt, s ? s->v : -1);
    }
    // object NOT owned by a shared_ptr -> weak_from_this() must be empty
    Node raw(3);
    std::weak_ptr<Node> w2 = raw.weak_from_this();
    std::printf("%d %d\n", (int)w2.expired(), cnt == 1);
    p.reset();
    std::printf("%d\n", (int)w.expired());
    // shared_from_this still works after weak_from_this
    auto q = std::make_shared<Node>(9);
    auto s = q->shared_from_this();
    std::printf("%d %ld\n", s->v, s.use_count());
    // enable_shared_from_this is copyable/movable; copy's weak_from_this is empty
    Node copy(*q);
    std::printf("%d\n", (int)copy.weak_from_this().expired());
    return 0;
}
