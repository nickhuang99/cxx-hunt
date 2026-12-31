#include <memory>
#include <functional>
#include <cstdio>
#include <cstddef>
int main() {
    std::unique_ptr<int> p(new int(3));
    std::hash<std::unique_ptr<int> > h;
    std::size_t a = h(p);
    std::printf("nonzero_eq=%d\n", (int)(a == h(p)));
    return 0;
}
