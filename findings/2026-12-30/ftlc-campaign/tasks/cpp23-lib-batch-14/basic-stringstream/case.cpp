#include <sstream>
#include <string>
#include <string_view>
#include <cstdio>
#include <utility>
int main(){
    std::stringstream ss; ss << "abc " << 123;
    std::printf("A:%s|good=%d\n", ss.str().c_str(), (int)ss.good());
    std::stringstream ss2("init 7", std::ios_base::in);
    std::string w; int x = 0; ss2 >> w >> x;
    std::printf("B:%s|%d|eof=%d\n", w.c_str(), x, (int)ss2.eof());
    std::stringstream ss3("hello", std::ios_base::out | std::ios_base::app);
    ss3 << "!";
    std::printf("C:%s\n", ss3.str().c_str());
    std::stringstream ss4(std::move(ss3));
    std::printf("D:%s\n", ss4.str().c_str());
    std::stringstream ss5; ss5.str("xyz"); ss5.seekg(0); char c = 0; ss5.get(c);
    std::printf("E:%c|%zu\n", c, ss5.str().size());
    std::string_view v = ss4.view();
    std::printf("F:%zu|%.3s\n", v.size(), v.data());
    std::stringstream ss6; ss6 << 1.5 << " " << true; std::printf("G:%s\n", ss6.str().c_str());
    return 0;
}
