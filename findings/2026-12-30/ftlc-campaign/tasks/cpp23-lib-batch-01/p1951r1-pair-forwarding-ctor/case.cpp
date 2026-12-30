// P1951R1 Default template arguments for std::pair's forwarding constructor
#include <utility>
#include <string>
#include <type_traits>
#include <cstdio>
int main() {
    // pair<T1,T2>(U&&, V&&) must now accept implicit conversions
    std::pair<std::string, int> p("abc", 42);
    std::pair<long, double> q(1, 2.5);
    std::pair<const int, std::string> r(7, "x");
    // brace-init of pair with different types still works (CTAD / copy)
    std::pair p2 = {std::string("s"), 1.5};
    std::printf("%s %d %ld %.1f %d %s\n", p.first.c_str(), p.second, q.first, q.second, r.first, r.second.c_str());
    std::printf("%s %.1f\n", p2.first.c_str(), p2.second);
    static_assert(std::is_same_v<decltype(p), std::pair<std::string, int>>);
}
