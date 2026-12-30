#include <future>
#include <utility>
#include <cstdio>
int main() {
    std::promise<int> a, b;
    a.set_value(1);
    b.set_value(2);
    using std::swap;
    swap(a, b);
    std::printf("a=%d b=%d\n", a.get_future().get(), b.get_future().get());
    return 0;
}
