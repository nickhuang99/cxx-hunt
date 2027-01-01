#include <iostream>
#include <string>

int main()
{
    using CT = std::char_traits<char>;
    CT::int_type e = CT::eof();
    std::cout << "eof() = " << e << '\n'
              << "not_eof(eof()) != eof(): " << std::boolalpha << (CT::not_eof(e) != e) << '\n'
              << "not_eof('A') == to_int_type('A'): " << (CT::not_eof(CT::to_int_type('A')) == CT::to_int_type('A')) << '\n';
}
