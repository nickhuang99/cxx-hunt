#include <string>
#include <cstdio>
int main(){ std::string s = "42"; std::printf("%d %d\n", std::stoi(s), (int)s.size()); }
