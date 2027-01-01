#include <iostream>
#include <locale>

// std::ctype<char>'s destructor is protected: derive to own a facet on the stack
struct my_ctype : std::ctype<char>
{
    explicit my_ctype(const mask* tbl) : std::ctype<char>(tbl) {}
    ~my_ctype() {}
};

int main()
{
    // a custom table: 'x' is classified as a space
    std::ctype<char>::mask mytable[std::ctype<char>::table_size] = {};
    mytable['x'] = std::ctype_base::space;

    my_ctype ct(mytable);                   // tbl non-null -> this table is used
    std::cout << std::boolalpha
              << "ct.is(space, 'x') = " << ct.is(std::ctype_base::space, 'x') << '\n'
              << "ct.is(space, 'a') = " << ct.is(std::ctype_base::space, 'a') << '\n';

    my_ctype def(nullptr);                  // tbl null -> classic_table() is used
    std::cout << "default ctype is(space, 'a') = " << def.is(std::ctype_base::space, 'a') << '\n';
}
