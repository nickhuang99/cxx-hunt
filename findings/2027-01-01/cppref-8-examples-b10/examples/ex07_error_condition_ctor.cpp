#include <iostream>
#include <system_error>

int main()
{
    std::error_condition def;                                       // (1) generic category, value 0
    std::error_condition cond(2, std::generic_category());          // (2)
    std::error_condition from_enum(std::errc::no_such_file_or_directory);   // (3)

    std::cout << "default: value=" << def.value() << ", " << def.message() << '\n'
              << "2/generic: value=" << cond.value() << ", " << cond.message() << '\n'
              << "from enum: value=" << from_enum.value() << ", " << from_enum.message() << '\n';
}
