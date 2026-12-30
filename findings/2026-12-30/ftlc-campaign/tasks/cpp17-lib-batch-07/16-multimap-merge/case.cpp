// multimap::merge — P0083R3 (C++17), cppreference container/multimap/merge example verbatim + duplicate boundary
#include <iostream>
#include <map>
#include <string>
int main() {
    std::multimap<int, std::string> ma{{1, "apple"}, {5, "pear"}, {10, "banana"}};
    std::multimap<int, std::string> mb{{2, "zorro"}, {4, "batman"}, {5, "X"}, {8, "alpaca"}};
    std::multimap<int, std::string> u;
    u.merge(ma);
    std::cout << "ma.size(): " << ma.size() << '\n';
    u.merge(mb);
    std::cout << "mb.size(): " << mb.size() << '\n';
    for (auto const& kv : u) std::cout << kv.first << ", " << kv.second << '\n';
    // boundary: multimap target keeps duplicates; a map source transfers all its keys
    std::multimap<int, int> dups{{1, 10}, {1, 11}};
    std::map<int, int> single{{1, 12}, {2, 20}};
    dups.merge(single);
    std::cout << "dups=" << dups.size() << " single=" << single.size() << " count1=" << dups.count(1) << '\n';
    return 0;
}
