#include <spanstream>
#include <string_view>
#include <cstdio>
#include <string>
int main(){
    static_assert(std::is_same_v<std::ispanstream, std::basic_ispanstream<char>>);
    std::string_view src = "42 3.5 word";
    std::ispanstream is(src);
    int i=0; double d=0; std::string w;
    is >> i >> d >> w;
    std::printf("%d %.1f %s %d\n", i, d, w.c_str(), (int)is.eof());
    char arr[] = "abc";
    std::ispanstream is2(std::span<char>(arr, 3));
    char c1=0, c2=0; is2 >> c1 >> c2;
    std::printf("%c%c %ld\n", c1, c2, (long)is2.span().size());
}
