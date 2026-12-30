#include <mutex>
#include <cstdio>
int main() {
    std::mutex m1, m2;
    std::scoped_lock lk(m1, m2);
    std::printf("ok\n");
    return 0;
}
