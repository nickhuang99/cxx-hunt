#include <exception>
#include <iostream>
#include <string_view>

int main()
{
    std::exception e1;                       // (1) default constructor
    std::exception e2(e1);                   // (2) copy constructor
    std::cout << "what() is non-null: " << std::boolalpha << (e1.what() != nullptr) << '\n'
              << "copy has same what(): " << (std::string_view(e1.what()) == e2.what()) << '\n';
}
