#include <functional>
#include <cstdio>
int main() {
    using namespace std::placeholders;
    auto f = std::bind([](int a, int b){ return a * 10 + b; }, _2, _1);
    std::printf("ph=%d\n", f(1, 2));
    return 0;
}
