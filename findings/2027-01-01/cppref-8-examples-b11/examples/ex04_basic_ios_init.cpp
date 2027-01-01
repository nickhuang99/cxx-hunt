#include <iostream>
#include <sstream>
#include <streambuf>

// my_ios exposes the protected basic_ios interface for the example
// (basic_ios::init is protected)
struct my_ios : std::basic_ios<char>
{
    void init_buf(std::streambuf* buf) { init(buf); }
};

int main()
{
    std::stringbuf buf;
    my_ios a;
    a.init_buf(&buf);

    std::cout << std::boolalpha
              << "rdbuf() == &buf:      " << (a.rdbuf() == &buf) << '\n'
              << "tie() == nullptr:     " << (a.tie() == nullptr) << '\n'
              << "good():               " << a.good() << '\n'
              << "exceptions() == 0:    " << (a.exceptions() == std::ios_base::goodbit) << '\n'
              << "flags() == skipws|dec:" << (a.flags() == (std::ios_base::skipws | std::ios_base::dec)) << '\n'
              << "precision() == 6:     " << (a.precision() == 6) << '\n'
              << "width() == 0:         " << (a.width() == 0) << '\n'
              << "fill() == widen(' '): " << (a.fill() == a.widen(' ')) << '\n';
}
