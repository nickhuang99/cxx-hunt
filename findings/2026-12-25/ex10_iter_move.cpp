#include <iostream>
#include <iterator>
#include <string>
#include <vector>

int main()
{
    std::vector<std::string> v{"alpha", "beta", "gamma"};

    auto it = v.begin();
    std::string s = std::ranges::iter_move(it);
    std::cout << s << '\n'
              << v[0].size() << '\n';
}
