#include <memory>
#include <functional>
#include <cstdio>
int main() {
    std::shared_ptr<int> p = std::make_shared<int>(3);
    std::hash<std::shared_ptr<int> > h;
    std::size_t a = h(p), b = h(p);
    std::printf("stable=%d zero=%d\n", (int)(a == b), (int)h(std::shared_ptr<int>()) == (int)h(std::shared_ptr<int>()));
    return 0;
}
