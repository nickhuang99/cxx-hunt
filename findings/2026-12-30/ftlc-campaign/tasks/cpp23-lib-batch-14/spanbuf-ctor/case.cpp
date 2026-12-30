#include <spanstream>
#include <span>
#include <cstdio>
#include <type_traits>
#include <utility>
int main(){
    std::spanbuf sb1;
    std::printf("A:%zu|%d\n", sb1.span().size(), (int)sb1.span().empty());
    std::spanbuf sb2(std::ios_base::out);
    std::printf("B:%zu|%d\n", sb2.span().size(), (int)sb2.span().empty());
    char buf[8] = {};
    std::spanbuf sb3{std::span<char>(buf, 8), std::ios_base::out};
    sb3.sputn("hey", 3);
    std::printf("C:%zu|%.3s\n", sb3.span().size(), buf);
    std::spanbuf sb4{std::move(sb3)};
    std::printf("D:%zu\n", sb4.span().size());
    std::printf("E:%lld\n", (long long)sb4.pubseekoff(0, std::ios_base::end, std::ios_base::out));
    static_assert(std::is_move_constructible_v<std::spanbuf>, "spanbuf must be move constructible");
    std::printf("F:traits=%d\n", (int)std::is_same_v<std::spanbuf, std::basic_spanbuf<char>>);
    return 0;
}
