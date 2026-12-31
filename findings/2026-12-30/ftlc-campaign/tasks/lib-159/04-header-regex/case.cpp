#include <regex>
#include <cstdio>
int main(){ std::printf("%d\n", (int)std::regex_match(std::string("ab"), std::regex("a."))); }
