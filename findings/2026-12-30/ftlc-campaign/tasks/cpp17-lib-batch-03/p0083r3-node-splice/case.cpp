// P0083R3 — Splicing Maps and Sets (node handle: extract / merge / insert)
#include <map>
#include <set>
#include <cstdio>

int main() {
    std::map<int, const char*> a = {{1, "one"}, {2, "two"}, {3, "three"}};
    std::map<int, const char*> b = {{3, "THREE"}, {4, "four"}};

    // extract by key returns a node handle owning the element; map shrinks
    auto nh = a.extract(2);
    std::printf("%d %zu %s\n", (int)nh.empty(), a.size(), nh.key() == 2 ? nh.mapped() : "?");
    // mutate the key in place — impossible with ordinary insert
    nh.key() = 20;
    auto ins = b.insert(std::move(nh));
    std::printf("%d %d %s %zu\n", (int)ins.inserted, ins.position->first, ins.position->second, b.size());
    // insert of an existing key fails, node handle is returned (still owning the element)
    auto nh2 = a.extract(1);
    nh2.key() = 3;
    auto ins2 = b.insert(std::move(nh2));
    std::printf("%d %d %d\n", (int)ins2.inserted, (int)ins2.node.empty(), (int)(ins2.node.key() == 3));
    // merge: nodes whose key is not present move over; colliding ones stay behind
    std::map<int, const char*> c = {{5, "five"}, {4, "FOUR"}};
    b.merge(c);
    std::printf("%zu %zu %s\n", b.size(), c.size(),
                c.count(4) ? c[4] : "none");          // key 3 moves? b also has no 3 now -> b gets it
    std::printf("%d\n", (int)(c.size() == 1));
    // set splicing
    std::set<int> s1 = {10, 20, 30}, s2 = {20, 40};
    auto s = s1.extract(10);
    s.value() = 15;
    s2.insert(std::move(s));
    s1.merge(s2);
    std::printf("%zu %zu\n", s1.size(), s2.size());
    for (int v : s1) std::printf("%d ", v);
    std::printf("\n");
    // node-handle insert hint form + iterator extract
    std::map<int, int> m = {{1, 10}, {2, 20}};
    auto it = m.find(2);
    auto h = m.extract(it);
    m.insert(std::move(h));        // reinsert: returns iterator of the element
    std::printf("%zu %zu\n", m.size(), m.count(2));
    return 0;
}
