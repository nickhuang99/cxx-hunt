#include <iostream>
#include <sstream>
#include <streambuf>

// my_ios exposes the protected basic_ios interface for the example
// (basic_ios::move is protected)
struct my_ios : std::basic_ios<char>
{
    void init_buf(std::streambuf* buf) { init(buf); }
    void move_from(my_ios& other) { move(other); }
};

int main()
{
    std::stringbuf buf;
    my_ios a, b;
    a.init_buf(&buf);
    a.setstate(std::ios_base::eofbit);    // give a a non-default state

    b.move_from(a);

    std::cout << std::boolalpha
              << "b.rdbuf() == nullptr: " << (b.rdbuf() == nullptr) << '\n'
              << "a.rdbuf() == &buf:   " << (a.rdbuf() == &buf) << '\n'
              << "b.eof():              " << b.eof() << '\n'
              << "a.tie() == nullptr:   " << (a.tie() == nullptr) << '\n'
              << "b.eof() == a.eof():   " << (b.eof() == a.eof()) << '\n';
}
