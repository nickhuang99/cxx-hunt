#include <future>
#include <utility>
#include <cstdio>
int main() {
    std::packaged_task<int()> a([]() { return 1; });
    std::packaged_task<int()> b([]() { return 2; });
    using std::swap;
    swap(a, b);
    a();
    std::printf("done\n");
    return 0;
}
