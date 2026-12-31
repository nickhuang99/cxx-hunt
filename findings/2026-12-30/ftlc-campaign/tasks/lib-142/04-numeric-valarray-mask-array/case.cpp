#include <valarray>
#include <cstdio>
int main() {
    std::valarray<int> v{1, 2, 3, 4};
    std::valarray<bool> m{true, false, true, false};
    std::valarray<int> r = v[m];
    std::printf("n=%d a=%d b=%d\n", (int)r.size(), r[0], r[1]);
    return 0;
}
