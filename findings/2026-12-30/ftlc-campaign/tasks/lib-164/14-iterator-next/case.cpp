#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v; for (int i = 0; i < 5; ++i) v.push_back(i * 10);
    std::vector<int>::iterator it = std::next(v.begin(), 2);
    std::vector<int>::iterator d = std::next(it, -1);
    std::printf("it=%d prev=%d\n", *it, *d);
    return 0;
}
