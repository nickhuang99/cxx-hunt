#include <print>
#include <sstream>
int main(){
    std::ostringstream os;
    std::println(os, "l {} {}", 1, 2.5);
    std::println(os);
    std::println(os, "{}", "tail");
    std::string s = os.str();
    std::printf("[%s] len=%zu\n", s.c_str(), s.size());
}
