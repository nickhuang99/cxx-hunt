#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v; v.push_back(1); v.push_back(2);
    std::move_iterator<std::vector<int>::iterator> it(v.begin());
    int x = *it;
    std::printf("val=%d same=%d\n", x, (int)(it.base() == v.begin()));
    return 0;
}
