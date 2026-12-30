// multiset::extract — P0083R3 (C++17), cppreference container/multiset/extract example verbatim + duplicate boundary
#include <iostream>
#include <set>
#include <string_view>
void print(std::string_view comment, const std::multiset<int>& data) {
    std::cout << comment;
    for (auto datum : data) std::cout << ' ' << datum;
    std::cout << '\n';
}
int main() {
    std::multiset<int> cont{1, 2, 3};
    print("Start:", cont);
    auto nh = cont.extract(1);
    nh.value() = 4;
    print("After extract and before insert:", cont);
    cont.insert(std::move(nh));
    print("End:", cont);
    // boundary: duplicates — extract(key) takes the FIRST equivalent element only
    std::multiset<int> dup{7, 7, 7, 8};
    auto nh2 = dup.extract(7);
    std::cout << "dup_size=" << dup.size() << " took=" << nh2.value() << " left7=" << dup.count(7) << '\n';
    auto nh3 = dup.extract(dup.begin());
    std::cout << "by_iter=" << nh3.value() << " dup_size=" << dup.size() << '\n';
    std::cout << "missing_empty=" << dup.extract(99).empty() << '\n';
    return 0;
}
