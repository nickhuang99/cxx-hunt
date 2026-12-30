#include <print>
#include <sstream>
#include <string>
int main(){
    std::ostringstream os;
    std::print(os, "os {} {:.3f}\n", 5, 1.0/3.0);
    std::print(os, "{}\n", std::string("lit"));
    std::print(os, "braces {{}} \n");
    std::string s = os.str();
    std::printf("[%s] len=%zu\n", s.c_str(), s.size());
}
