#include <ostream>
#include <sstream>
#include <format>
#include <string>
#include <cstdio>
int main(){
    std::ostringstream os;
    std::string name = "world";
    int n = 42;
    std::vprint_unicode(os, "hello {} #{:<4}", std::make_format_args(name, n));
    std::string r = os.str();
    std::printf("A:len=%zu [%s]\n", r.size(), r.c_str());
    bool threw = false; std::ostringstream os2;
    try { std::vprint_unicode(os2, "{", std::make_format_args(name)); } catch (const std::format_error&) { threw = true; }
    std::printf("B:format_error=%d\n", (int)threw);
    std::ostringstream os3; os3.setstate(std::ios_base::badbit);
    std::vprint_unicode(os3, "{}", std::make_format_args(name));
    std::printf("C:bad=%d\n", (int)os3.bad());
    std::vprint_unicode(os, "{}", std::make_format_args(name));  // appended
    std::printf("D:[%s]\n", os.str().c_str());
    return 0;
}
