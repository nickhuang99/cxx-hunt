#include <iostream>
#include <unordered_set>

int main()
{
    std::unordered_multiset<int> s{3, 1, 2, 1};

    std::cout << "size = " << s.size() << '\n'
              << "count(1) = " << s.count(1) << '\n'
              << "count(9) = " << s.count(9) << '\n';
}
