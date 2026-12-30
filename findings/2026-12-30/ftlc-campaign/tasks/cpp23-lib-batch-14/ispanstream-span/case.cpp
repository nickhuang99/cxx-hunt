#include <spanstream>
#include <span>
#include <string>
#include <cstdio>
int main(){
    char a[] = "hello world";
    std::ispanstream s{std::span<char>(a, 5)};
    std::span<const char> sp = s.span();
    std::printf("A:%zu|%.5s\n", sp.size(), sp.data());
    s.span(std::span<char>(a, 11));
    char out[12] = {}; s.read(out, 11);
    std::printf("B:%s|%d\n", out, (int)s.eof());
    std::string str = "range!";
    s.clear(); s.span(str);
    char o2[8] = {}; s.read(o2, 6);
    std::printf("C:%s\n", o2);
    std::string empty;
    s.clear(); s.span(empty);
    std::printf("D:%zu\n", s.span().size());
    char c = 0; s.get(c);
    std::printf("E:fail=%d\n", (int)s.fail());
    return 0;
}
