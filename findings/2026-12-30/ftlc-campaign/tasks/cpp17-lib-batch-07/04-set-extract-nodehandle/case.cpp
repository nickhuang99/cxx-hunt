// set::extract — second table row on the same page: node_handle ownership / pointer stability / insert_return_type
#include <iostream>
#include <set>
int main() {
    std::set<int> a{1, 2, 3}, b{100};
    auto nh = a.extract(1);
    const int* p = &nh.value();
    auto ins = b.insert(std::move(nh));                // node transferred into another set
    std::cout << "inserted=" << ins.inserted << " ptr_stable=" << (p == &*b.find(1))
              << " a_size=" << a.size() << " b_size=" << b.size() << '\n';
    // duplicate target: insert(node_type&&) fails and hands the node back still owning the element
    std::set<int> d{1, 2, 9};
    auto nh2 = d.extract(1);
    auto r2 = b.insert(std::move(nh2));
    std::cout << "dup_inserted=" << r2.inserted << " still_owned=" << r2.node.value()
              << " d_size=" << d.size() << '\n';
    // extract() leaves the container valid and the remaining iterators intact
    std::set<int> e{4, 5, 6};
    auto first = e.begin(); auto last = e.end();
    auto nh3 = e.extract(std::next(first));
    int sum = 0; for (auto it = e.begin(); it != e.end(); ++it) sum += *it;
    std::cout << "rest=" << e.size() << " sum=" << sum << " took=" << nh3.value()
              << " last_minus_first=" << std::distance(e.begin(), e.end()) << '\n';
    (void)last;
    return 0;
}
