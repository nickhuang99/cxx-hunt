#include <spanstream>
#include <span>
#include <cstdio>
#include <utility>
int main(){
    char a[] = "abc", b[] = "xyz";
    std::ispanstream x{std::span<char>(a, 3)};
    std::ispanstream y{std::span<char>(b, 3)};
    char c1 = 0, c2 = 0, c3 = 0, c4 = 0;
    x.get(c1); y.get(c2);
    swap(x, y);            // ADL: std::swap(basic_ispanstream&, basic_ispanstream&)
    x.get(c3); y.get(c4);
    std::printf("A:%c%c%c%c\n", c1, c2, c3, c4);
    using std::swap;
    swap(x, y);
    char c5 = 0; x.get(c5);
    std::printf("B:%c\n", c5);
    return 0;
}
