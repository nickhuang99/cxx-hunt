#include <regex>
#include <cstdio>
int main(){ std::regex re("a+"); printf("%d\n", (int)std::regex_match(std::string("aaa"), re)); }
