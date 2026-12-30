// multiset::extract — second table row on the same page: node_handle ownership, cross-container insert, insert_return_type
#include <iostream>
#include <set>
int main() {
    std::multiset<int> ms{1, 1, 2};
    auto nh = ms.extract(1);
    std::cout << "took=" << nh.value() << " size=" << ms.size() << " left1=" << ms.count(1) << '\n';
    nh.value() = 5;
    std::multiset<int> dst{0, 5};
    auto it = dst.insert(std::move(nh));          // multiset::insert(node) -> iterator, duplicates accepted
    std::cout << "it_value=" << *it << " dst_size=" << dst.size() << " count5=" << dst.count(5) << '\n';
    // a multiset node inserted into a set: duplicate key is handed back in r.node
    std::set<int> s{5, 6};
    auto nh2 = dst.extract(5);
    auto r2 = s.insert(std::move(nh2));
    std::cout << "set_dup_inserted=" << r2.inserted << " still=" << r2.node.value()
              << " s_size=" << s.size() << '\n';
    // extract(iterator) of a duplicate position
    std::multiset<int> mm{2, 2, 2};
    auto nh3 = mm.extract(mm.begin());
    std::cout << "iter_took=" << nh3.value() << " rest=" << mm.size() << '\n';
    return 0;
}
