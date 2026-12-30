#include <spanstream>
#include <span>
#include <cstdio>
#include <utility>
int main(){
    char a[8] = {}, b[8] = {};
    std::spanstream x{std::span<char>(a, 8)};
    std::spanstream y{std::span<char>(b, 8)};
    x << "one"; y << "two";
    const char* pa = x.span().data(); const char* pb = y.span().data();
    swap(x, y);            // ADL free swap(basic_spanstream&, basic_spanstream&)
    std::printf("A:%d|%d\n", (int)(x.span().data() == pb), (int)(y.span().data() == pa));
    std::printf("B:%.3s|%.3s\n", x.span().data(), y.span().data());
    using std::swap; swap(x, y);
    std::printf("C:%.3s|%.3s\n", x.span().data(), y.span().data());
    return 0;
}
