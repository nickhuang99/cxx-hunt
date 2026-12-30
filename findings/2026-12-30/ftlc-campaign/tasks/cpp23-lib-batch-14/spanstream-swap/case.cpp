#include <spanstream>
#include <span>
#include <cstdio>
int main(){
    char a[8] = {}, b[8] = {};
    std::spanstream x{std::span<char>(a, 8)};
    std::spanstream y{std::span<char>(b, 8)};
    x << "one"; y << "two";
    const char* pa = x.span().data(); const char* pb = y.span().data();
    x.swap(y);
    std::printf("A:%d|%d\n", (int)(x.span().data() == pb), (int)(y.span().data() == pa));
    std::printf("B:%.3s|%.3s\n", x.span().data(), y.span().data());
    x << "!"; y << "?";
    std::printf("C:%.4s|%.4s\n", x.span().data(), y.span().data());
    return 0;
}
