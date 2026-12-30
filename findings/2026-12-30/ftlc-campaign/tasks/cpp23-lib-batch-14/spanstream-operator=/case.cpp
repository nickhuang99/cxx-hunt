#include <spanstream>
#include <span>
#include <cstdio>
#include <type_traits>
#include <utility>
int main(){
    char a[8] = "aa", b[8] = "bb";
    std::spanstream x{std::span<char>(a, 8)};
    std::spanstream y{std::span<char>(b, 8)};
    x << "X"; y << "Y";
    std::spanstream& ref = (x = std::move(y));
    std::printf("A:%d\n", (int)(&ref == &x));
    std::printf("B:%zu|%.1s|%zu|%.1s\n", a[0]?2:0, a, 1, x.span().data());
    x << "Z";
    std::printf("C:%s|%zu\n", b, x.span().size());
    static_assert(!std::is_copy_assignable_v<std::spanstream>);
    static_assert(std::is_move_assignable_v<std::spanstream>);
    std::printf("D:ok\n");
    return 0;
}
