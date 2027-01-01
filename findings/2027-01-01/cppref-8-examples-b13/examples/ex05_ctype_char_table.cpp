#include <iostream>
#include <locale>

int main()
{
    std::locale loc("C");
    const std::ctype<char>& ct = std::use_facet<std::ctype<char>>(loc);

    // table() returns a pointer to the classification table (size table_size)
    const std::ctype<char>::mask* tbl = ct.table();
    std::cout << std::boolalpha
              << "table_size = " << std::ctype<char>::table_size << '\n'
              << "table is non-null: " << (tbl != nullptr) << '\n'
              << "tbl['a'] & alpha:  " << ((tbl['a'] & std::ctype_base::alpha) != 0) << '\n'
              << "tbl['1'] & digit:  " << ((tbl['1'] & std::ctype_base::digit) != 0) << '\n';
}
