#include <thread>
#include <functional>
#include <cstdio>
int main() {
    std::hash<std::thread::id> h;
    std::thread::id a = std::this_thread::get_id();
    std::thread::id b = a;
    std::printf("same=%d eq=%d\n", (int)(h(a) == h(b)), (int)(a == b));
    return 0;
}
