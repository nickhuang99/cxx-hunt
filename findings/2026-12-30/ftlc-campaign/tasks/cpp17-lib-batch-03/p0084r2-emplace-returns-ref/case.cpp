// P0084R2 — emplace* return type changed from void to iterator (reference)
#include <vector>
#include <map>
#include <set>
#include <deque>
#include <list>
#include <forward_list>
#include <cstdio>
#include <string>

int main() {
    std::vector<std::string> v;
    auto it = v.emplace(v.end(), "abc");
    std::printf("%zu %s %d\n", v.size(), it->c_str(), (int)(it == v.begin()));
    std::string& ref = v.emplace_back(3, 'x');   // C++17: emplace_back returns reference
    std::printf("%s %d\n", ref.c_str(), (int)(&ref == &v[1]));
    auto it3 = v.emplace(v.begin(), "zero");
    std::printf("%s %d\n", it3->c_str(), (int)(it3 == v.begin()));

    std::deque<int> dq;
    int& di = dq.emplace_front(1);     // C++17: emplace_front returns reference
    int& dj = dq.emplace_back(3);      // C++17: emplace_back returns reference
    auto dk = dq.emplace(dq.begin() + 1, 2);
    std::printf("%d %d %d %zu\n", di, dj, *dk, dq.size());

    std::list<int> ls;
    int& lr = ls.emplace_back(1);       // C++17: returns reference
    auto li = ls.emplace(ls.begin(), 0);
    std::printf("%d %d %zu\n", lr, *li, ls.size());

    std::map<int, std::string> m;
    auto mi = m.emplace(1, "one");           // return type std::pair<iterator,bool>
    std::printf("%d %s %d\n", mi.first->first, mi.first->second.c_str(), (int)mi.second);
    auto mj = m.emplace_hint(m.end(), 2, "two");
    std::printf("%d %s\n", mj->first, mj->second.c_str());

    std::set<int> s;
    auto si = s.emplace(5);                   // set::emplace returns pair<iterator,bool>
    auto sj = s.emplace_hint(s.end(), 6);
    std::printf("%d %d %d %zu\n", *si.first, (int)si.second, *sj, s.size());

    std::forward_list<int> fl;
    fl.emplace_after(fl.before_begin(), 1);   // forward_list::emplace_after unchanged
    std::printf("%d\n", fl.front());
    return 0;
}
