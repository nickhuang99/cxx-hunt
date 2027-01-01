#include <iostream>
#include <string>

int main()
{
    using CT = std::char_traits<char>;
    CT::int_type i = CT::to_int_type('A');
    char c = CT::to_char_type(i);
    std::cout << "to_int_type('A') = " << i << '\n'
              << "to_char_type(...) = " << c << '\n';
}
