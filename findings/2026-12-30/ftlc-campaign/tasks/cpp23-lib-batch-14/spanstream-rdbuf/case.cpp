#include <spanstream>
#include <span>
#include <cstdio>
#include <type_traits>
int main(){
    char a[8] = {};
    std::spanstream s{std::span<char>(a, 8)};
    std::basic_spanbuf<char>* p = s.rdbuf();
    static_assert(std::is_same_v<decltype(s.rdbuf()), std::basic_spanbuf<char>*>);
    s << "abc";
    std::printf("A:%d|%zu|%zu\n", (int)(p == s.rdbuf()), p->span().size(), s.span().size());
    std::printf("B:%.3s\n", p->span().data());
    std::printf("C:%lld\n", (long long)p->pubseekoff(0, std::ios_base::end, std::ios_base::out));
    std::printf("D:const=%d\n", (int)std::is_same_v<decltype(std::declval<const std::spanstream&>().rdbuf()), std::basic_spanbuf<char>*>);
    return 0;
}
