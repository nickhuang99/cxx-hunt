#include <ostream>
#include <sstream>
#include <format>
#include <string>
#include <cstdio>
int main(){
    std::ostringstream os;
    std::string name = "world";
    int n = 7;
    std::vprint_nonunicode(os, "{}={:+d} {{{}}}", std::make_format_args(name, n, name));
    std::string r = os.str();
    std::printf("A:len=%zu [%s]\n", r.size(), r.c_str());
    bool threw = false; std::ostringstream os2;
    try { std::vprint_nonunicode(os2, "}", std::make_format_args(name)); } catch (const std::format_error&) { threw = true; }
    std::printf("B:format_error=%d\n", (int)threw);
    std::ostringstream os3; os3.setstate(std::ios_base::badbit);
    std::vprint_nonunicode(os3, "{}", std::make_format_args(name));
    std::printf("C:bad=%d\n", (int)os3.bad());
    // wide? only char is guaranteed; check unicode text passes through bytes
    std::ostringstream os4; std::string u = "\xe4\xb8\xad"; 
    std::vprint_nonunicode(os4, "<{}>", std::make_format_args(u));
    std::printf("D:%zu\n", os4.str().size());
    return 0;
}
