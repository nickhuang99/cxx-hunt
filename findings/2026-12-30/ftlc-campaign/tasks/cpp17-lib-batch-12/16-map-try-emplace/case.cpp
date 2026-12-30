// std::map::try_emplace (C++17, N4279): does not construct the mapped value when the key
// is already present; overloads (1) const Key& (2) Key&& (4) hint+const Key& (5) hint+Key&&
#include <cstdio>
#include <map>
#include <string>
#include <type_traits>
struct Cnt {
    static int ctor;
    int v;
    Cnt(int a, char b) : v(a + (int)b) { ++ctor; }
    Cnt(const Cnt& o) : v(o.v) { ++ctor; }
    Cnt(Cnt&& o) noexcept : v(o.v) { ++ctor; }
    Cnt& operator=(const Cnt&) = delete;
    Cnt& operator=(Cnt&&) = delete;
};
int Cnt::ctor = 0;
int main() {
    std::map<int, Cnt> m;
    auto r1 = m.try_emplace(1, 3, 'x');           // (1) key absent -> constructs once
    static_assert(std::is_same_v<decltype(r1), std::pair<std::map<int, Cnt>::iterator, bool>>);
    int c1 = Cnt::ctor;
    auto r2 = m.try_emplace(1, 9, 'y');           // key present -> NOTHING constructed
    int c2 = Cnt::ctor;
    auto h1 = m.try_emplace(m.end(), 2, 4, 'z');  // (5) hint overload, new key
    auto h2 = m.try_emplace(m.begin(), 2, 7, 'w'); // key present -> nothing constructed
    int c3 = Cnt::ctor;
    printf("r1=%d r2=%d c1=%d c2=%d h1=%d h2=%d c3=%d v1=%d v2=%d size=%zu\n",
           (int)r1.second, (int)r2.second, c1, c2 - c1, h1->first, h2->second.v, c3 - c2, m.find(1)->second.v, m.find(2)->second.v, m.size());
    // (2) key rvalue overload: key present -> k is not moved from (try_emplace only looks it up)
    std::map<std::string, std::string> s;
    std::string k = "k";
    auto t1 = s.try_emplace(k, "v1");
    auto t2 = s.try_emplace(std::move(k), "v2");
    printf("t1=%d t2=%d k=[%s] v=[%s]\n", t1.second, t2.second, k.c_str(), s["k"].c_str());
    return 0;
}
