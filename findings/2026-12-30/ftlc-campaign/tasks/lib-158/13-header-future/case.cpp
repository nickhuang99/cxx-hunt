#include <future>
#include <cstdio>
int main() {
    std::promise<int> p;
    std::future<int> f = p.get_future();
    p.set_value(42);
    int v = f.get();
    int ok = (int)f.valid();
    printf("%d %d\n", v, ok);
    return 0;
}
