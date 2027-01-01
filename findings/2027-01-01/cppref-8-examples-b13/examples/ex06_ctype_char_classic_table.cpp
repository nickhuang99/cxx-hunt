#include <iostream>
#include <locale>

int main()
{
    // classic_table() is the classification table of the minimal "C" locale
    const std::ctype<char>::mask* tbl = std::ctype<char>::classic_table();
    std::cout << std::boolalpha
              << "classic_table() is non-null: " << (tbl != nullptr) << '\n'
              << "isalpha('z'): " << ((tbl['z'] & std::ctype_base::alpha) != 0) << '\n'
              << "isalpha('9'): " << ((tbl['9'] & std::ctype_base::alpha) != 0) << '\n'
              << "isspace(' '): " << ((tbl[' '] & std::ctype_base::space) != 0) << '\n';
}
