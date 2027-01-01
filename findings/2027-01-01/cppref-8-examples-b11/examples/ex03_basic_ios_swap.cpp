#include <iostream>
#include <sstream>
#include <streambuf>

// my_ios exposes the protected basic_ios interface for the example
// (basic_ios::swap is protected)
struct my_ios : std::basic_ios<char>
{
    void init_buf(std::streambuf* buf) { init(buf); }
    void swap_with(my_ios& other) { swap(other); }
};

int main()
{
    std::stringbuf buf1, buf2;
    my_ios a, b;
    a.init_buf(&buf1);
    b.init_buf(&buf2);
    a.setstate(std::ios_base::eofbit);

    a.swap_with(b);

    std::cout << std::boolalpha
              << "a.rdbuf() still &buf1: " << (a.rdbuf() == &buf1) << '\n'
              << "b.rdbuf() still &buf2: " << (b.rdbuf() == &buf2) << '\n'
              << "a.eof() after swap:    " << a.eof() << '\n'
              << "b.eof() after swap:    " << b.eof() << '\n';
}
