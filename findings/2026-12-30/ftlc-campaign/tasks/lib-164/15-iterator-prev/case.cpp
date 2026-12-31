#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v; for (int i = 0; i < 4; ++i) v.push_back(i + 1);
    std::vector<int>::iterator e = v.end();
    std::printf("last=%d third=%d\n", *std::prev(e), *std::prev(e, 3));
    return 0;
}
