#include <iostream>
#include <sstream>
#include <streambuf>
#include <type_traits>

int main()
{
    std::stringbuf buf;
    std::iostream s(&buf);                 // (1) initialize with streambuf sb
    std::cout << std::boolalpha
              << "rdbuf() == &buf: " << (s.rdbuf() == &buf) << '\n'
              << "gcount() == 0:   " << (s.gcount() == 0) << '\n';

    s << "42";
    int x = 0;
    s >> x;
    std::cout << "round-trip through the stream buffer: " << x << '\n';

    // (2) copy construction is not allowed (deleted)
    static_assert(!std::is_copy_constructible_v<std::iostream>);
    std::cout << "std::iostream is copy-constructible: "
              << std::is_copy_constructible_v<std::iostream> << '\n';
}
