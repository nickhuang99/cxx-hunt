#include <utility>
#include <type_traits>
#include <cstdio>
int main() {
    std::pair p{1, 2.5};     // pair<int,double>
    std::printf("f=%d s=%.1f is=%d\n", p.first, p.second, (int)std::is_same<decltype(p), std::pair<int, double>>::value);
    return 0;
}
