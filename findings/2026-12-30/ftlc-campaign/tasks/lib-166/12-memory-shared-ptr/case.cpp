#include <memory>
#include <cstdio>
int main() {
    std::shared_ptr<int> p = std::make_shared<int>(9);
    std::shared_ptr<int> q = p;
    std::printf("v=%d use=%ld bool=%d\n", *p, (long)p.use_count(), (int)(bool)q);
    q.reset();
    std::printf("use=%ld\n", (long)p.use_count());
    return 0;
}
