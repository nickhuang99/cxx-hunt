#include <print>
#include <string>
int main(){
    std::print("{} {} {:.2f}\n", "x", 42, 3.14159);
    std::print("{} {}\n", std::string("s"), 'c');
    std::string out = std::format("{}+{}", 1, 2);
    std::print("{}\n", out);
}
