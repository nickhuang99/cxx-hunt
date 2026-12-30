#include <sstream>
#include <string>
#include <string_view>
#include <cstdio>
int main(){
    std::stringbuf sb1;
    sb1.sputn("abc", 3);
    std::string_view v1 = sb1.view();
    std::printf("A:%zu|%.3s\n", v1.size(), v1.data());
    std::stringbuf sb2("init", std::ios_base::in);
    std::printf("B:%c\n", sb2.sgetc());
    std::stringbuf sb3(std::ios_base::out);
    sb3.sputn("xyz", 3);
    std::string s3 = std::move(sb3).str();
    std::printf("C:%s|%zu|%zu\n", s3.c_str(), s3.size(), sb3.str().size());
    std::stringbuf sb4(std::move(sb1));
    std::printf("D:%zu|%.3s\n", sb4.view().size(), sb4.view().data());
    std::stringbuf sb5; sb5 = std::move(sb4);
    std::printf("E:%zu|%.3s\n", sb5.view().size(), sb5.view().data());
    std::stringbuf sb6;
    for (int i = 0; i < 200; ++i) sb6.sputc(char('a' + i % 26));
    std::printf("F:%zu|%c%c\n", sb6.str().size(), sb6.str()[0], sb6.str()[199]);
    std::printf("G:%d\n", (int)(sb5.get_allocator() == std::allocator<char>()));
    std::printf("I:%lld\n", (long long)sb6.pubseekoff(0, std::ios_base::end, std::ios_base::out));
    std::stringbuf sb7("tail", std::ios_base::in | std::ios_base::ate);
    std::printf("J:%s|%lld\n", sb7.str().c_str(), (long long)sb7.pubseekoff(0, std::ios_base::cur, std::ios_base::out));
    return 0;
}
