// std::scoped_lock is C++17 (P0156R2); under -std=c++11 gcc/clang reject, ftlc accepts
#include <mutex>
#include <cstdio>
int main() {
    std::mutex a, b;
    std::scoped_lock lk(a, b);
    std::printf("ok\n");
    return 0;
}
