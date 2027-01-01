#include <iostream>
#include <locale>

int main()
{
    std::locale loc("C");
    const std::ctype<char>& ct = std::use_facet<std::ctype<char>>(loc);

    // (1) one character
    std::cout << std::boolalpha
              << "is(alpha, '7') = " << ct.is(std::ctype_base::alpha, '7') << '\n'
              << "is(alpha, 'a') = " << ct.is(std::ctype_base::alpha, 'a') << '\n';

    // (2) a whole range: fills vec with each character's classification mask
    const char s[] = "a1 ";
    std::ctype<char>::mask vec[3];
    ct.is(s, s + 3, vec);
    std::cout << "range: alpha? " << ((vec[0] & std::ctype_base::alpha) != 0)
              << " " << ((vec[1] & std::ctype_base::alpha) != 0)
              << " " << ((vec[2] & std::ctype_base::alpha) != 0) << '\n';
}
