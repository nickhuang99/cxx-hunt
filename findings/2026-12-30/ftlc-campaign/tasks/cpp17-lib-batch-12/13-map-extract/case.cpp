// std::map::extract (C++17, P0083R3). cppreference container/map/extract example + boundaries.
#include <cstdio>
#include <map>
#include <string>
#include <memory>
int main() {
    // cppreference Notes example: change a key without reallocating
    std::map<int, std::string> m{{1, "mango"}, {2, "papaya"}, {3, "guava"}};
    auto nh = m.extract(2);
    nh.key() = 4;
    m.insert(std::move(nh));
    printf("m=%zu k1=%s k3=%s k4=%s\n", m.size(), m.at(1).c_str(), m.at(3).c_str(), m.at(4).c_str());
    // missing key -> empty handle
    auto none = m.extract(99);
    printf("none_empty=%d size=%zu\n", (int)none.empty(), m.size());
    // insert(node) with a duplicate key: inserted=false, node stays populated
    auto dup = m.extract(4);
    auto dup2 = m.extract(1);
    (void)dup2;
    printf("dup_pre=%d\n", dup.key());
    m.insert(std::move(dup));
    // move-only mapped type
    std::map<int, std::unique_ptr<int>> mo;
    mo.emplace(1, std::make_unique<int>(5));
    auto mnh = mo.extract(1);
    printf("mo_empty=%d mo_val=%d mo_size=%zu\n", (int)mnh.empty(), *mnh.mapped(), mo.size());
    // position overload
    std::map<int, int> q{{10, 1}, {20, 2}};
    auto qh = q.extract(q.cbegin());
    printf("pos_key=%d pos_val=%d q_size=%zu\n", qh.key(), qh.mapped(), q.size());
    return 0;
}
