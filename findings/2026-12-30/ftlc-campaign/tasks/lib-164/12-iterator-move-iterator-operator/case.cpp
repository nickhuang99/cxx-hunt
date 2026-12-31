#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v(5, 0);
    std::move_iterator<std::vector<int>::iterator> a(v.begin() + 4), b(v.begin() + 1);
    std::vector<int>::difference_type d = a - b;
    std::move_iterator<std::vector<int>::iterator> c = a - 2;
    std::printf("d=%ld c=%ld\n", (long)d, (long)(c.base() - v.begin()));
    return 0;
}
