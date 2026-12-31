#include <unordered_map>
#include <cstdio>
int main() {
    std::unordered_map<int, int> m;
    m[1] = 10; m[2] = 20; m[1] += 5;
    std::printf("size=%zu v=%d hf=%d ke=%d max_load>0=%d\n", m.size(), m[1],
                m.hash_function()(7) == std::hash<int>()(7),
                (int)m.key_eq()(3, 3), (int)(m.max_load_factor() > 0.0f));
    return 0;
}
