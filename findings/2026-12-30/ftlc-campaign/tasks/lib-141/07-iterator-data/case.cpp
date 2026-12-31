#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3};
    int a[2] = {4, 5};
    std::printf("%d %d same=%d\n", *std::data(v), *std::data(a), (int)(std::data(a) == a));
    return 0;
}
