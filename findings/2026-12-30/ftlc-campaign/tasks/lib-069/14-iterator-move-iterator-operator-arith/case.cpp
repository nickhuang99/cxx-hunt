#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v(4, 0);
    v[2] = 5;
    std::move_iterator<std::vector<int>::iterator> it(v.begin());
    it += 2;
    int a = *it;
    --it;
    int b = *it;
    ++it;
    it -= 1;
    std::printf("a=%d b=%d idx=%ld\n", a, b, (long)(it.base() - v.begin()));
    return 0;
}
