#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v(3, 0);
    std::move_iterator<std::vector<int>::iterator> a(v.begin());
    std::move_iterator<std::vector<int>::iterator> b(v.begin() + 2);
    a = b;
    std::printf("eq=%d idx=%ld\n", (int)(a.base() == b.base()), (long)(a.base() - v.begin()));
    return 0;
}
