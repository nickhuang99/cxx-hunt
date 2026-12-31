#include <memory>
#include <functional>
#include <cstdio>
int main() {
    auto p = std::make_shared<int>(1);
    auto q = p;
    std::hash<std::shared_ptr<int>> h;
    std::printf("same=%d\n", (int)(h(p) == h(q)));
    return 0;
}
