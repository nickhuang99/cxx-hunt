#include <memory>
#include <cstdio>
int main() {
    std::unique_ptr<int> p(new int(5));
    std::shared_ptr<int> s = std::make_shared<int>(6);
    std::printf("u=%d s=%d use=%d\n", *p, *s, (int)s.use_count());
    return 0;
}
