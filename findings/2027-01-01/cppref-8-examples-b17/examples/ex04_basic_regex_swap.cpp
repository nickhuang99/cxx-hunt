#include <iostream>
#include <regex>
#include <string>

int main()
{
    std::regex a("a+"), b("b+");
    a.swap(b);                             // exchange contents

    std::cout << std::boolalpha
              << "a now matches 'bbb': " << std::regex_match(std::string("bbb"), a) << '\n'
              << "b now matches 'aaa': " << std::regex_match(std::string("aaa"), b) << '\n';
}
