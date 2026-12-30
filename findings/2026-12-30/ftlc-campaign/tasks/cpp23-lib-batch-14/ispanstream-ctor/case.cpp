#include <spanstream>
#include <span>
#include <string>
#include <array>
#include <cstdio>
#include <type_traits>
#include <utility>
int main(){
    char buf[] = "12 abc";
    std::ispanstream s1{std::span<char>(buf, 6)};
    int i = 0; s1 >> i;
    std::printf("A:%d|%d|%zu\n", i, (int)(bool)s1, s1.span().size());
    std::string str = "99 xyz";
    std::ispanstream s2{str};
    int j = 0; s2 >> j;
    std::printf("B:%d\n", j);
    std::array<char, 5> arr{'h','e','l','l','o'};
    std::ispanstream s3{arr};
    char c[6] = {}; s3.read(c, 5);
    std::printf("C:%s|eof=%d\n", c, (int)s3.eof());
    std::ispanstream s4{std::move(s1)};
    std::printf("D:%d|%zu\n", (int)(bool)s4, s4.span().size());
    static_assert(!std::is_copy_constructible_v<std::ispanstream>);
    static_assert(std::is_move_constructible_v<std::ispanstream>);
    std::printf("E:ok\n");
    return 0;
}
