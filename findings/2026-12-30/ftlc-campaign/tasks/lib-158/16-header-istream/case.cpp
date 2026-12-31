#include <istream>
#include <sstream>
#include <cstdio>
int main() {
    std::istringstream is("12 abc");
    int n = 0; std::string s;
    is >> n >> s;
    printf("%d %s\n", n, s.c_str());
    return 0;
}
