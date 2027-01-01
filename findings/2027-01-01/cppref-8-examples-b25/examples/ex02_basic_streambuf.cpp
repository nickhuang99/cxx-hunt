#include <iostream>
#include <streambuf>

struct MyBuf : std::streambuf
{
    std::string buf;                       // the controlled character sequence
    MyBuf() { setg(&buf[0], &buf[0], &buf[0]); }
};

int main()
{
    MyBuf b;
    std::cout << std::boolalpha
              << "gptr == eback at start: " << (b.gptr() == b.eback()) << '\n'
              << "pbase == nullptr: " << (b.pbase() == nullptr) << '\n'
              << "sgetc() == eof: " << (b.sgetc() == std::char_traits<char>::eof()) << '\n';
}
