#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v;
    v.push_back(1); v.push_back(2);
    std::move_iterator<std::vector<int>::iterator> it(v.begin() + 1);
    std::printf("b=%d same=%d\n", *it.base(), (int)(it.base() == v.begin() + 1));
    return 0;
}
