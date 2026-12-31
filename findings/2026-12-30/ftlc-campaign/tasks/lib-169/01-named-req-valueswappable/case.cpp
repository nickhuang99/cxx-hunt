#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v;
    v.push_back(1); v.push_back(2); v.push_back(3);
    std::iter_swap(v.begin(), v.begin() + 2);
    std::iter_swap(v.begin() + 1, v.begin() + 1);
    std::printf("%d %d %d\n", v[0], v[1], v[2]);
    return 0;
}
