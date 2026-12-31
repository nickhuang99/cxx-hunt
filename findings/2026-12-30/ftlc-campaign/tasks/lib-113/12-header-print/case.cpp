#include <print>
#include <string>
int main(){ std::string s = std::format("{}:{}", 7, "ok"); std::print("{}\n", s); std::println("n={}", s.size()); }
