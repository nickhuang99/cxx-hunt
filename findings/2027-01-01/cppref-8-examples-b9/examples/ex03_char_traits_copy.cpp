#include <iostream>
#include <string>

int main()
{
    using CT = std::char_traits<char>;
    char dst[6] = "xxxxx";
    char src[6] = "hello";
    char* r = CT::copy(dst, src, 5);
    dst[5] = '\0';
    std::cout << "copy result = " << dst << '\n'
              << "returned dst: " << std::boolalpha << (r == dst) << '\n';
}
