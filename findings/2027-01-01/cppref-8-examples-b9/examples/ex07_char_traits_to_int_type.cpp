#include <iostream>
#include <string>

int main()
{
    using CT = std::char_traits<char>;
    CT::int_type a = CT::to_int_type('x');
    CT::int_type b = CT::to_int_type('y');
    std::cout << "to_int_type('x') = " << a << '\n'
              << "to_int_type('y') = " << b << '\n'
              << "a < b: " << std::boolalpha << (a < b) << '\n';
}
