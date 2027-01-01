#include <functional>
#include <iostream>
#include <string>

int main()
{
    std::plus<> add;                       // transparent (C++14)
    std::cout << "add(2, 3) = " << add(2, 3) << '\n'
              << "add(std::string(\"a\"), \"b\") = "
              << add(std::string("a"), std::string("b")) << '\n';

    std::plus<int> addi;
    std::cout << "plus<int>{}(10, 20) = " << addi(10, 20) << '\n';
}
