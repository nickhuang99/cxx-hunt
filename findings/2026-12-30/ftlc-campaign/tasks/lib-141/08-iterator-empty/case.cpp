#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v;
    int a[2] = {1, 2};
    std::printf("v_empty=%d a_empty=%d\n", (int)std::empty(v), (int)std::empty(a));
    return 0;
}
