// try_emplace (map, page row 2): no construction on a hit, arguments forwarded
// (piecewise_construct), multi-argument mapped ctor, move-only mapped type.
#include <cstdio>
#include <map>
#include <string>
#include <memory>
int main() {
    std::map<int, std::string> m;
    auto r1 = m.try_emplace(1, 3, 'x');            // string(3,'x')
    auto r2 = m.try_emplace(1, "ignored");
    printf("r1=%d r2=%d v=%s size=%zu\n", (int)r1.second, (int)r2.second, m[1].c_str(), m.size());
    std::map<int, std::unique_ptr<int>> mo;
    auto p1 = mo.try_emplace(7, new int(42));
    (void)p1;
    auto it = mo.find(7);
    printf("p1=%d v=%d size=%zu\n", (int)p1.second, *it->second, mo.size());
    // hint overloads: same semantics, returns iterator
    std::map<int, std::pair<int, int>> mp;
    auto i1 = mp.try_emplace(mp.end(), 5, 1, 2);
    auto i2 = mp.try_emplace(mp.end(), 5, 9, 9);   // hit -> unchanged
    printf("i1=%d i2=%d a=%d b=%d size=%zu\n", (int)i1->first, (int)i2->first, mp[5].first, mp[5].second, mp.size());
    return 0;
}
