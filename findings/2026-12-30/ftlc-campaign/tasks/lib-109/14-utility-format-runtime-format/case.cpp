#include <format>
#include <string>
#include <cstdio>
int main(){ std::string s = std::format(std::runtime_format("{} {}", 1, 2)); std::printf("%s\n", s.c_str()); }
