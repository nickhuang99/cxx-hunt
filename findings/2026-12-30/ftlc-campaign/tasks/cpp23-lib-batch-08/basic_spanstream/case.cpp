#include <spanstream>
#include <type_traits>
#include <cstdio>
#include <string>
int main(){
    static_assert(std::is_same_v<std::spanstream, std::basic_spanstream<char>>);
    static_assert(std::is_same_v<std::wspanstream, std::basic_spanstream<wchar_t>>);
    static_assert(std::is_base_of_v<std::iostream, std::spanstream>);
    char buf[32] = {};
    std::spanstream ss(std::span<char>(buf, sizeof buf));
    ss << "abc " << 123;
    ss.seekg(0);
    std::string s; int n=0;
    ss >> s >> n;
    std::printf("%s %d n=%ld\n", s.c_str(), n, (long)ss.span().size());
    char buf2[8] = {};
    std::spanstream t(std::span<char>(buf2, sizeof buf2));
    ss.swap(t);
    std::printf("swapped=%d\n", (int)(t.span().size() == 32));
}
