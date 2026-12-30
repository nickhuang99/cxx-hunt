// P1209R0 + P1115R3 — Consistent container erasure (std::erase / std::erase_if)
#include <cstdio>
#include <deque>
#include <forward_list>
#include <list>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

int main() {
    std::vector<int> v{1, 2, 3, 2, 4, 2};
    auto n1 = std::erase(v, 2);                      // P1209R0
    std::printf("vec n=%zu size=%zu", n1, v.size());

    std::vector<int> w{1, 2, 3, 4, 5, 6};
    auto n2 = std::erase_if(w, [](int x){ return x % 2 == 0; });
    std::printf(" vec_ei=%zu size=%zu", n2, w.size());

    std::deque<int> d{1, 2, 2, 3};
    auto n3 = std::erase(d, 2);
    std::printf(" deque=%zu", n3);

    std::list<int> l{1, 2, 2, 3};
    auto n4 = std::erase(l, 2);
    std::printf(" list=%zu", n4);

    std::forward_list<int> fl{1, 2, 2, 3};
    auto n5 = std::erase(fl, 2);                     // P1115R3 added forward_list erase
    std::printf(" fl=%zu", n5);

    std::string s = "aabbccbb";
    auto n6 = std::erase(s, 'b');
    std::printf(" str=%zu s=%s", n6, s.c_str());

    std::map<int, int> m{{1, 1}, {2, 2}, {3, 3}};
    auto n7 = std::erase_if(m, [](const auto& p){ return p.first % 2 == 1; });
    std::printf(" map=%zu size=%zu", n7, m.size());

    std::set<int> st{5, 6, 7, 8};
    auto n8 = std::erase_if(st, [](int x){ return x > 6; });
    std::printf(" set=%zu", n8);

    std::unordered_map<int, int> um{{1, 1}, {2, 2}};
    auto n9 = std::erase_if(um, [](const auto& p){ return p.second == 2; });
    std::printf(" um=%zu\n", n9);
    return 0;
}
