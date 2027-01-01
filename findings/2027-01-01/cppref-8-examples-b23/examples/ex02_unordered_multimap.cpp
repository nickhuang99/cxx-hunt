#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int main()
{
    std::unordered_multimap<int, std::string> m{{1, "a"}, {2, "b"}, {2, "c"}};

    std::cout << "size = " << m.size() << '\n'
              << "count(2) = " << m.count(2) << '\n';

    auto r = m.equal_range(2);             // all elements whose key is 2
    std::vector<std::string> v;
    for (auto it = r.first; it != r.second; ++it)
        v.push_back(it->second);
    std::sort(v.begin(), v.end());         // unordered_multimap iteration order is unspecified
    for (const auto& s : v) std::cout << s << ' ';
    std::cout << '\n';
}
