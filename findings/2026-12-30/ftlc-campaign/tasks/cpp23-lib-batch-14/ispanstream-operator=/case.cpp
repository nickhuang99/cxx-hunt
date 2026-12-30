#include <spanstream>
#include <span>
#include <cstdio>
#include <type_traits>
#include <utility>
int main(){
    char a[] = "aaa 1", b[] = "bbb 2";
    std::ispanstream x{std::span<char>(a, 5)};
    std::ispanstream y{std::span<char>(b, 5)};
    char c1 = 0, c2 = 0;
    x >> c1; y >> c2;
    std::ispanstream& ref = (x = std::move(y));
    std::printf("A:%d\n", (int)(&ref == &x));
    char c3 = 0; x >> c3;
    std::printf("B:%c %c %c\n", c1, c2, c3);
    static_assert(!std::is_copy_assignable_v<std::ispanstream>);
    static_assert(std::is_move_assignable_v<std::ispanstream>);
    std::printf("C:ok\n");
    return 0;
}
