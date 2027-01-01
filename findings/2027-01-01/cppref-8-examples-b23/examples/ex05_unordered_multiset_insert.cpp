#include <iostream>
#include <unordered_set>

int main()
{
    std::unordered_multiset<int> s;
    s.insert(1);
    s.insert(1);                           // duplicate kept
    auto it = s.insert(2);                 // returns an iterator to the inserted element
    std::cout << "inserted 2 -> " << *it << ", size = " << s.size() << '\n';
}
