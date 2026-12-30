#include <spanstream>
#include <span>
#include <cstdio>
#include <utility>
#include <type_traits>
int main(){
    char a[8] = {}, b[8] = {};
    std::spanstream x{std::span<char>(a, 8)};
    std::spanstream y{std::span<char>(b, 8)};
    static_assert(std::is_swappable_v<std::spanstream>);
    x << "aaa"; y << "bbb";
    const char* pa = x.span().data(); const char* pb = y.span().data();
    std::swap(x, y);
    std::printf("A:%d|%d\n", (int)(x.span().data() == pb), (int)(y.span().data() == pa));
    std::printf("B:%.3s|%.3s\n", x.span().data(), y.span().data());
    return 0;
}
