#include <iostream>
#include <sstream>
#include <utility>

template <class Stream>
void demo()
{
    Stream a, b;
    a.str("hello");                 // all three string-stream types have str()
    b = std::move(a);               // move assignment
    std::cout << b.str() << '\n';
}

int main()
{
    demo<std::istringstream>();     // Template:cpp/io/basic_stringstream/operator=
    demo<std::ostringstream>();
    demo<std::stringstream>();
}
