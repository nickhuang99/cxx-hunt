#include <spanstream>
#include <span>
#include <cstdio>
#include <type_traits>
int main(){
    char a[] = "hello";
    std::ispanstream s{std::span<char>(a, 5)};
    std::basic_spanbuf<char>* p = s.rdbuf();
    static_assert(std::is_same_v<decltype(s.rdbuf()), std::basic_spanbuf<char>*>);
    std::printf("A:%d|%zu\n", (int)(p == s.rdbuf()), p->span().size());
    char c = 0; s.get(c);
    std::printf("B:%c|%zu\n", c, s.rdbuf()->span().size());
    std::printf("C:%lld\n", (long long)s.rdbuf()->pubseekoff(0, std::ios_base::cur, std::ios_base::in));
    std::printf("D:const=%d\n", (int)std::is_same_v<decltype(std::declval<const std::ispanstream&>().rdbuf()), std::basic_spanbuf<char>*>);
    return 0;
}
