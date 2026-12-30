#include <memory>
#include <cstdio>
int main() {
    std::unique_ptr<int> p(new int(42));
    std::unique_ptr<int> q = std::move(p);
    std::printf("moved=%d null=%d\n", *q, (int)(p == nullptr));
    std::shared_ptr<int> s = std::make_shared<int>(7);
    std::printf("use=%ld val=%d\n", s.use_count(), *s);
    return 0;
}
