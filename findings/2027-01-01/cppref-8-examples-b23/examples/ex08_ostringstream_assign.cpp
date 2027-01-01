#include <iostream>
#include <sstream>

int main()
{
    std::ostringstream a, b;
    a << "hello ";
    b << "world";
    a = std::move(b);                      // move assignment: a now holds "world"

    std::cout << a.str() << '\n';
}
