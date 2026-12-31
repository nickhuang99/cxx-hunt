#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3};
    auto it = v.begin();
    std::printf("deref=%d next=%d\n", *it, *(it + 2));
    return 0;
}
