#include <cstring>
#include <iostream>
#include <regex>

int main()
{
    std::regex_error e1(std::regex_constants::error_badbrace);
    std::regex_error e2(std::regex_constants::error_complexity);

    e1 = e2;                               // assign contents
    std::cout << std::boolalpha
              << "what() equal after assign: " << (std::strcmp(e1.what(), e2.what()) == 0) << '\n'
              << "code() == complexity: " << (e1.code() == std::regex_constants::error_complexity) << '\n';
}
