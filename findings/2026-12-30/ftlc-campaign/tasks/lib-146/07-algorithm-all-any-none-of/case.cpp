#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{2, 4, 6};
    std::printf("all=%d any=%d none=%d\n",
        (int)std::all_of(v.begin(), v.end(), [](int x){ return x % 2 == 0; }),
        (int)std::any_of(v.begin(), v.end(), [](int x){ return x > 5; }),
        (int)std::none_of(v.begin(), v.end(), [](int x){ return x < 0; }));
    return 0;
}
