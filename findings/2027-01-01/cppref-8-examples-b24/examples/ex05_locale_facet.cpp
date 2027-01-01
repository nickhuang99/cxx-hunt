#include <iostream>
#include <locale>

int main()
{
    const std::locale& loc = std::locale::classic();

    // facets are owned by the locale; use_facet returns a reference to one
    const std::ctype<char>& ct = std::use_facet<std::ctype<char>>(loc);
    std::cout << std::boolalpha
              << "is upper('A'): " << ct.is(std::ctype<char>::upper, 'A') << '\n'
              << "has_facet<collate<char>>: " << std::has_facet<std::collate<char>>(loc) << '\n'
              << "has_facet<num_put<char>>: " << std::has_facet<std::num_put<char>>(loc) << '\n';
}
