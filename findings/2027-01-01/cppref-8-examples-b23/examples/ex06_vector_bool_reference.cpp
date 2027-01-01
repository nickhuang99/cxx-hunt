#include <iostream>
#include <vector>

int main()
{
    std::vector<bool> v{false, true, false};

    std::vector<bool>::reference r = v[1]; // proxy object, not a real bool&
    std::cout << std::boolalpha << "r = " << r << '\n';
    r = false;                             // assigning through the proxy changes v[1]
    std::cout << "v[1] = " << v[1] << '\n';
}
