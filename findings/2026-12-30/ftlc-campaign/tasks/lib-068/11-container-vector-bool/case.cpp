#include <vector>
#include <cstdio>
int main() {
    std::vector<bool> v(3, false);
    v[1] = true;
    std::vector<bool>::reference r = v[1];
    v.flip();
    long n = 0;
    for (std::size_t i = 0; i < v.size(); ++i) if (v[i]) ++n;
    v[1] = true;
    std::printf("r=%d n=%ld b1=%d\n", (int)r, n, (int)(bool)v[1]);
    return 0;
}
