// min repro: mixing make_reverse_iterator with v.rend() (issue #32 repro) still fails in 0.5.5
#include <algorithm>
#include <vector>
int main() {
    std::vector<int> v{1, 2, 3};
    auto it = std::find_if(std::make_reverse_iterator(v.end()), v.rend(), [](int x) { return x == 2; });
    return it == v.rend();
}
