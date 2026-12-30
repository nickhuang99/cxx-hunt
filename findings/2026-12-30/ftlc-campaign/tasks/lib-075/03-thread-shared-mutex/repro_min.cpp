// <shared_mutex> / std::shared_mutex is C++17 (P0152R1); under -std=c++11 gcc/clang reject, ftlc accepts
#include <shared_mutex>
#include <cstdio>
int main() {
    std::shared_mutex m;
    m.lock(); m.unlock();
    std::printf("ok\n");
    return 0;
}
