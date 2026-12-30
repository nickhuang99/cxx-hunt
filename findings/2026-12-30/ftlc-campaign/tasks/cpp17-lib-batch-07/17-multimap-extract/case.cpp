// multimap::extract — P0083R3 (C++17), cppreference container/multimap/extract example verbatim + duplicate boundary
#include <iostream>
#include <map>
#include <string_view>
void print(std::string_view comment, const std::multimap<int, char>& data) {
    std::cout << comment;
    for (auto [k, v] : data) std::cout << ' ' << k << '(' << v << ')';
    std::cout << '\n';
}
int main() {
    std::multimap<int, char> cont{{1, 'a'}, {2, 'b'}, {3, 'c'}};
    print("Start:", cont);
    auto nh = cont.extract(1);
    nh.key() = 4;
    print("After extract and before insert:", cont);
    cont.insert(std::move(nh));
    print("End:", cont);
    // boundary: duplicate keys — extract(key) removes the FIRST equivalent element
    std::multimap<int, char> dup{{5, 'x'}, {5, 'y'}, {6, 'z'}};
    auto nh2 = dup.extract(5);
    std::cout << "dup_size=" << dup.size() << " took=" << nh2.key() << nh2.mapped()
              << " count5=" << dup.count(5) << '\n';
    std::cout << "missing_empty=" << dup.extract(99).empty() << '\n';
    return 0;
}
