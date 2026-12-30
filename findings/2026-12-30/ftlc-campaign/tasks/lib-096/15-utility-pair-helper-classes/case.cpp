#include <utility>
#include <cstdio>
int main() {
    std::pair<int,int> p(1,2);
    std::pair<int,int> q = std::make_pair(3, 4);
    p = q;
    std::printf("p=%d,%d\n", p.first, p.second);
    return 0;
}
