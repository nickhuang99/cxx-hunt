#include <iostream>
#include <map>
#include <string>

int main()
{
    std::multimap<int, std::string> m{{1, "a"}, {2, "b"}, {2, "c"}};

    std::cout << "count(2) = " << m.count(2) << '\n';          // duplicate keys allowed
    for (const auto& [k, v] : m)
        std::cout << k << ':' << v << ' ';
    std::cout << '\n';

    auto r = m.equal_range(2);                                 // all elements with key 2
    for (auto it = r.first; it != r.second; ++it)
        std::cout << it->second << ' ';
    std::cout << '\n';
}
