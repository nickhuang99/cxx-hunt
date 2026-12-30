// set::extract — P0083R3 (C++17), cppreference container/set/extract
#include <iostream>
#include <set>
struct MoveOnly {
    int v;
    explicit MoveOnly(int x) : v(x) {}
    MoveOnly(const MoveOnly&) = delete;
    MoveOnly& operator=(const MoveOnly&) = delete;
    MoveOnly(MoveOnly&&) = default;
    MoveOnly& operator=(MoveOnly&&) = default;
    bool operator<(const MoveOnly& o) const { return v < o.v; }
};
int main() {
    std::set<int> s{1, 2, 3};
    auto nh = s.extract(2);                       // (2) key overload
    std::cout << "empty=" << nh.empty() << " value=" << nh.value() << " size=" << s.size() << '\n';
    nh.value() = 20;                              // the key is mutable inside the node handle
    std::set<int> dst{10};
    auto r = dst.insert(std::move(nh));           // insert(node_type&&) -> insert_return_type
    std::cout << "inserted=" << r.inserted << " dst_size=" << dst.size() << " pos=" << *r.position << '\n';
    auto nh2 = s.extract(s.begin());              // (1) iterator overload
    std::cout << "by_iter=" << nh2.value() << " size=" << s.size() << '\n';
    s.insert(std::move(nh2));
    auto nh3 = s.extract(99);                     // (2) missing key -> empty node handle
    std::cout << "missing_empty=" << nh3.empty() << " size=" << s.size() << '\n';
    std::set<MoveOnly> ms;
    ms.emplace(7);
    auto mnh = ms.extract(ms.begin());            // extract is the only way to take a move-only object out
    MoveOnly moved = std::move(mnh.value());
    std::cout << "move_only=" << moved.v << " ms_size=" << ms.size() << '\n';
    return 0;
}
