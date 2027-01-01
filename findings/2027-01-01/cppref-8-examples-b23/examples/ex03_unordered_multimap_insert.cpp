#include <iostream>
#include <string>
#include <unordered_map>

int main()
{
    std::unordered_multimap<int, std::string> m;

    m.insert({1, "one"});                  // always inserts (duplicates allowed)
    m.insert({1, "uno"});
    m.insert({2, "two"});

    std::cout << "size = " << m.size() << ", count(1) = " << m.count(1) << '\n';
}
