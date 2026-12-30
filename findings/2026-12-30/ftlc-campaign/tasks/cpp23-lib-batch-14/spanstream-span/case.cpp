#include <spanstream>
#include <span>
#include <string>
#include <cstdio>
int main(){
    char a[16] = {};
    std::spanstream s{std::span<char>(a, 16)};
    s << "abc";
    std::span<const char> sp = s.span();
    std::printf("A:%zu|%.3s\n", sp.size(), sp.data());
    char b[8] = {};
    s.span(std::span<char>(b, 8));
    s.clear(); s << "XY";
    std::printf("B:%zu|%s\n", s.span().size(), b);
    std::string str = "rangebuf";
    s.span(str);
    s.clear(); s << "R";
    std::printf("C:%s|%zu\n", str.c_str(), s.span().size());
    return 0;
}
