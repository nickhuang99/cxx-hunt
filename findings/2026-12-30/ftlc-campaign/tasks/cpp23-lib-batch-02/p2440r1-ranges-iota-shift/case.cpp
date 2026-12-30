// P2440R1: ranges::iota, ranges::shift_left, ranges::shift_right
#include <numeric>
#include <algorithm>
#include <ranges>
#include <vector>
#include <cstdio>

int main() {
    std::vector<int> w(5);
    auto e = std::ranges::iota(w, 1);               // w = 1..5
    std::vector<int> v{1, 2, 3, 4, 5};
    auto ne = std::ranges::shift_left(v, 2);        // {3,4,5,?,?}
    std::vector<int> s{1, 2, 3, 4, 5};
    std::ranges::shift_right(s, 2);                 // {?,?,1,2,3}
    std::printf("iota=%d..%d iota_end=%d left=%d,%d,%d left_dist=%d right=%d,%d,%d\n",
                w[0], w[4], (int)(e.out == w.end()),
                v[0], v[1], v[2], (int)std::ranges::distance(ne.begin(), ne.end()),
                s[2], s[3], s[4]);
    return 0;
}
