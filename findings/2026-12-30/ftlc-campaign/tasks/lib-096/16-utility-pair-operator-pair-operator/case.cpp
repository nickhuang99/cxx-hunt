#include <utility>
#include <cstdio>
int main() {
    std::pair<int,int> a(1,2);
    std::pair<long,long> b(7,8);
    a = b;
    std::pair<int,int> c;
    c = std::make_pair(9, 10);
    std::printf("a=%d,%d c=%d,%d\n", a.first, a.second, c.first, c.second);
    return 0;
}
