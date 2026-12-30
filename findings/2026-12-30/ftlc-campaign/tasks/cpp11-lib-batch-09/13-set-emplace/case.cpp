// std::set::emplace (C++11, container/set/emplace)
#include <set>
#include <string>
#include <utility>
#include <cstdio>
int main() {
    std::set<std::pair<int,int>> sp;
    auto p1 = sp.emplace(3, 4);
    printf("p1 ok=%d first=%d second=%d size=%zu\n", (int)p1.second, p1.first->first, p1.first->second, sp.size());
    auto p2 = sp.emplace(3, 4);            // duplicate -> not inserted
    printf("dup ok=%d size=%zu\n", (int)p2.second, sp.size());
    std::set<std::string> ss;
    auto p3 = ss.emplace("abcd", 4, 'x');  // std::string(4, 'x')
    printf("str=%s ok=%d\n", p3.first->c_str(), (int)p3.second);
    auto p4 = ss.emplace("ab");            // const char* ctor
    printf("str2=%s\n", p4.first->c_str());
    std::set<int> si;
    si.emplace(1); si.emplace(0); si.emplace(2);
    printf("order=%d,%d,%d\n", *si.begin(), *std::next(si.begin()), *std::next(si.begin(),2));
    return 0;
}
