#include <memory>
#include <cstdio>
int main() {
    std::weak_ptr<int> w;
    {
        std::shared_ptr<int> s = std::make_shared<int>(8);
        w = s;
        std::shared_ptr<int> l = w.lock();
        std::printf("expired=%d v=%d use=%ld\n", (int)w.expired(), l ? *l : -1, (long)w.use_count());
    }
    std::printf("expired_after=%d lock_null=%d\n", (int)w.expired(), (int)(w.lock() == std::shared_ptr<int>()));
    return 0;
}
