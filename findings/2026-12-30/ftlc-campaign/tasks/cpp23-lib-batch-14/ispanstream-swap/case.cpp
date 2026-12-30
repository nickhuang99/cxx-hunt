#include <spanstream>
#include <span>
#include <cstdio>
int main(){
    char a[] = "abc", b[] = "xyz";
    std::ispanstream x{std::span<char>(a, 3)};
    std::ispanstream y{std::span<char>(b, 3)};
    char c1 = 0, c2 = 0, c3 = 0, c4 = 0;
    x.get(c1); y.get(c2);
    x.swap(y);
    x.get(c3); y.get(c4);
    std::printf("A:%c%c%c%c\n", c1, c2, c3, c4);
    std::printf("B:%zu|%zu\n", x.span().size(), y.span().size());
    char c5 = 0, c6 = 0; x.get(c5); y.get(c6);
    std::printf("C:%c%c\n", c5, c6);
    return 0;
}
