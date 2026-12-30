// extract (unordered_multiset, cppreference page row 2): key + position overloads,
// node handle transposition into another container, no copy of the element,
// references to other elements stay valid.
#include <cstdio>
#include <iterator>
#include <string>
#include <unordered_set>
int main() {
    std::unordered_multiset<std::string> s{"a", "a", "b"};
    auto nh = s.extract("a");                 // (2) key overload: ONE element, value "a"
    printf("val=%s empty=%d size=%zu count_a=%zu\n", nh.value().c_str(), (int)nh.empty(), s.size(), s.count("a"));
    std::unordered_multiset<std::string> dst;
    auto it = dst.insert(std::move(nh));      // node insert -> iterator to the spliced element
    printf("dst=%zu dst_a=%zu ins=%s src=%zu\n", dst.size(), dst.count("a"), it->c_str(), s.size());
    auto nh2 = s.extract("b");                // the other key, deterministically
    auto it2 = dst.insert(std::move(nh2));
    printf("dst2=%zu has_a=%zu has_b=%zu ins2=%s\n", dst.size(), dst.count("a"), dst.count("b"), it2->c_str());
    // (1) position overload + reference stability of untouched elements
    std::unordered_multiset<int> n{10, 20, 30};
    const int* p = &*n.find(10);
    auto pos = n.find(20);
    auto nh3 = n.extract(pos);
    printf("pos_val=%d size=%zu stable=%d\n", nh3.value(), n.size(), (int)(p == &*n.find(10)));
    // missing key -> empty handle
    auto none = n.extract(42);
    printf("miss_empty=%d\n", (int)none.empty());
    return 0;
}
