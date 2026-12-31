#include <cstdio>
#include <cstddef>
struct NP {
    int* p;
    NP() : p(0) {}
    NP(std::nullptr_t) : p(0) {}
    NP(int* q) : p(q) {}
    explicit operator bool() const { return p != 0; }
    bool operator==(const NP& o) const { return p == o.p; }
    bool operator!=(const NP& o) const { return p != o.p; }
};
int main() {
    NP a;
    int x = 3;
    NP b(&x);
    std::printf("a_null=%d b_null=%d eq=%d\n", (int)(a == NP()), (int)(bool)b, (int)(a != b));
    return 0;
}
