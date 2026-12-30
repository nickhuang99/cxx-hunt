#include <spanstream>
#include <span>
#include <cstdio>
#include <type_traits>
#include <utility>
int main(){
    char buf[16] = {};
    std::spanstream s1{std::span<char>(buf, 16)};
    s1 << "hi";
    std::span<const char> sp1 = s1.span();
    std::printf("A:%zu|%.2s\n", sp1.size(), sp1.data());
    char buf2[8] = {};
    std::spanstream s2{std::span<char>(buf2, 8), std::ios_base::out};
    s2 << "12345";
    std::span<const char> sp2 = s2.span();
    std::printf("B:%zu|%.5s\n", sp2.size(), sp2.data());
    std::spanstream s3{std::move(s2)};
    std::printf("C:%zu|%.5s\n", s3.span().size(), s3.span().data());
    static_assert(!std::is_copy_constructible_v<std::spanstream>);
    static_assert(std::is_move_constructible_v<std::spanstream>);
    std::printf("D:ok\n");
    return 0;
}
