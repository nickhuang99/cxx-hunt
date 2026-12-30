#include <spanstream>
#include <span>
#include <cstdio>
#include <utility>
#include <type_traits>
int main(){
    char a[] = "123", b[] = "456";
    std::ispanstream x{std::span<char>(a, 3)};
    std::ispanstream y{std::span<char>(b, 3)};
    static_assert(std::is_swappable_v<std::ispanstream>);
    char c1 = 0, c2 = 0;
    x.get(c1); y.get(c2);
    std::swap(x, y);
    char c3 = 0, c4 = 0;
    x.get(c3); y.get(c4);
    std::printf("A:%c%c%c%c\n", c1, c2, c3, c4);
    std::printf("B:%zu|%zu\n", x.span().size(), y.span().size());
    return 0;
}
