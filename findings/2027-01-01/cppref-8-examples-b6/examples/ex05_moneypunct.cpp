#include <iostream>
#include <locale>

int main()
{
    const std::moneypunct<char>& mp = std::use_facet<std::moneypunct<char>>(std::locale("C"));
    std::cout << "decimal_point: '" << mp.decimal_point() << "'\n"
              << "thousands_sep: '" << mp.thousands_sep() << "'\n"
              << "frac_digits:   " << int(mp.frac_digits()) << '\n'
              << "curr_symbol:   '" << mp.curr_symbol() << "'\n"
              << "positive_sign: '" << mp.positive_sign() << "'\n"
              << "grouping:      " << int(mp.grouping()[0]) << '\n';
}
