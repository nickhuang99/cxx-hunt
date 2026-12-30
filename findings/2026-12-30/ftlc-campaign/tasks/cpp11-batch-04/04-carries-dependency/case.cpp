// 04-carries-dependency — positive penetrating case (N2556/N2643, [[carries_dependency]])
// Exercises: [[carries_dependency]] on a function declaration (before return type),
// on a parameter (after the parameter name — the grammar-valid position),
// on a member function, and use with memory_order_consume / std::kill_dependency.
#include <cstdio>
#include <atomic>

[[carries_dependency]] int* load_ptr(std::atomic<int*> &a) {
    return a.load(std::memory_order_consume);
}

int* use_ptr(int* p [[carries_dependency]]) {
    return p;
}

struct Holder {
    int* p;
    [[carries_dependency]] int* get() const { return p; }
};

int main() {
    int val = 7;
    std::atomic<int*> a(&val);
    int* p = load_ptr(a);
    int* q = use_ptr(p);
    int* r = std::kill_dependency(q);
    Holder h{q};
    std::printf("val %d %d %d %d\n", *p, *q, *r, *h.get());
    return 0;
}
