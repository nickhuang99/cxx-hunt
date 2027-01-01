#include <iostream>
#include <ios>
#include <sstream>

int main()
{
    std::streamoff off = 3;                     // implementation-defined signed integral
    std::cout << "sizeof(streamoff) = " << sizeof(std::streamoff) << '\n'
              << "streamoff(-1) < 0: " << std::boolalpha << (std::streamoff(-1) < 0) << '\n';

    std::istringstream in("abcdef");
    in.seekg(off);                              // use as a seek offset
    char c = 0;
    in.get(c);
    std::cout << "char at offset 3: " << c << '\n'
              << "tellg() == 4: " << (in.tellg() == std::streamoff(4)) << '\n';
}
