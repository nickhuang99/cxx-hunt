#include <utility>
#include <tuple>
#include <string>
#include <cstdio>
int main() {
    std::pair<int, std::string> p(std::piecewise_construct, std::forward_as_tuple(3), std::forward_as_tuple(2, 'x'));
    std::printf("a=%d b=%s\n", p.first, p.second.c_str());
    return 0;
}
