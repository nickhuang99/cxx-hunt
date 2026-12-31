#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3};
    std::printf("d=%d\n", *std::data(v));
    return 0;
}
