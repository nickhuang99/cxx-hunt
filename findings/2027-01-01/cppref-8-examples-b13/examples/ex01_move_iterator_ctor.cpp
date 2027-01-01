#include <iostream>
#include <iterator>
#include <vector>
#include <string>

int main()
{
    std::vector<std::string> src{"alpha", "beta"};

    // (1) default constructor: the underlying iterator is value-initialized
    std::move_iterator<std::vector<std::string>::iterator> d;
    std::cout << std::boolalpha << "default == default: " << (d == decltype(d){}) << '\n';

    // (2) constructed from an iterator
    std::move_iterator<std::vector<std::string>::iterator> first(src.begin());
    std::cout << "*first (as rvalue ref, not moved yet): '" << *first << "'\n";

    std::string taken = *first;              // moves the string out of src[0]
    std::cout << "taken:     '" << taken << "'\n"
              << "src[0] now: '" << src[0] << "' (empty / moved-from)\n";
}
