// P1004R2 constexpr std::vector
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/vector.html
// Why: std::vector usable in constant evaluation (constexpr parsing / lookup tables).
#include <vector>
#include <algorithm>
#include <cstdio>

constexpr int build() {
    std::vector<int> v;
    for (int i = 0; i < 10; ++i) v.push_back(i * i);
    v.pop_back();
    v.erase(v.begin());
    v.insert(v.begin(), 42);
    v.resize(12, -1);
    std::vector<int> w(v.begin(), v.begin() + 3);
    int s = 0;
    for (int x : v) s += x;
    return s * 100 + (int)w.size() * 10 + (int)(v.capacity() >= 12);
}
static_assert(build() > 0);

constexpr bool ops() {
    std::vector<int> a{1,2,3};
    a.emplace_back(4);
    std::vector<int> b = a;
    b[0] = 9;
    bool ok = a != b && a == std::vector<int>{1,2,3,4} && a.front() == 1 && b.back() == 4;
    a.clear();
    ok = ok && a.empty() && !b.empty();
    std::vector<int> c(5, 7);
    ok = ok && c.size() == 5 && c[4] == 7;
    return ok;
}
static_assert(ops());

int main() {
    printf("%d %d\n", build(), (int)ops());
    std::vector<int> r{3,1,2};
    std::sort(r.begin(), r.end());
    printf("%d %d %d\n", r[0], r[1], r[2]);
    return 0;
}
