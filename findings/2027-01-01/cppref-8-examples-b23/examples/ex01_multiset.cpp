#include <iostream>
#include <set>

int main()
{
    std::multiset<int> s{3, 1, 2, 1};

    std::cout << "size = " << s.size() << " (duplicates kept)\n";
    for (int x : s) std::cout << x << ' ';
    std::cout << '\n';
    std::cout << "count(1) = " << s.count(1) << '\n';
    s.erase(s.find(1));                    // erase ONE element with value 1
    std::cout << "after erasing one 1, size = " << s.size() << '\n';
}
