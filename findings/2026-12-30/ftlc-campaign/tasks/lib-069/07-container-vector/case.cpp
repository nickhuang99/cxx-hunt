#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v;
    v.reserve(8);
    std::size_t cap = v.capacity();
    for (int i = 0; i < 5; ++i) v.push_back(i * i);
    v.insert(v.begin() + 1, 99);
    v.erase(v.begin() + 2);
    v.shrink_to_fit();
    std::printf("cap=%d sz=%zu a0=%d a1=%d a2=%d back=%d\n", (int)(cap >= 8), v.size(), v[0], v[1], v[2], v.back());
    return 0;
}
