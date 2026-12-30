// multimap::extract — second table row on the same page: node handle key mutation and cross-container insert
#include <iostream>
#include <map>
#include <string>
int main() {
    std::multimap<int, std::string> cont{{1, "a"}, {1, "b"}, {3, "c"}};
    auto nh = cont.extract(cont.begin());          // iterator overload
    std::cout << "empty=" << nh.empty() << " key=" << nh.key() << " mapped=" << nh.mapped()
              << " size=" << cont.size() << '\n';
    nh.key() = 2;
    nh.mapped() = "B";
    std::map<int, std::string> dst{{2, "existing"}};
    auto r = dst.insert(std::move(nh));            // map target: duplicate key hands the node back
    std::cout << "inserted=" << r.inserted << " still_key=" << r.node.key()
              << " still_mapped=" << r.node.mapped() << " dst_size=" << dst.size() << '\n';
    std::multimap<int, std::string> mm2;
    auto it2 = mm2.insert(std::move(r.node));     // multimap::insert(node) -> iterator, duplicates accepted
    std::cout << "mm2_size=" << mm2.size() << " val=" << mm2.begin()->second << '\n';
    auto v = *it2;
    std::cout << "pos_key=" << v.first << " pos_val=" << v.second << '\n';
    return 0;
}
