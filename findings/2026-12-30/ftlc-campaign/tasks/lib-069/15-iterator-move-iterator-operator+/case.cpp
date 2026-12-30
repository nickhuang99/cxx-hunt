#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v(3, 0);
    v[2] = 9;
    std::move_iterator<std::vector<int>::iterator> it(v.begin());
    std::move_iterator<std::vector<int>::iterator> a = it + 2;
    std::move_iterator<std::vector<int>::iterator> b = 1 + it;
    std::printf("a=%d b=%ld\n", *a, (long)(b.base() - v.begin()));
    return 0;
}
