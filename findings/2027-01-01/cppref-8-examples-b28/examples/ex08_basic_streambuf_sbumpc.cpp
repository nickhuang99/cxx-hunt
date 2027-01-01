#include <iostream>
#include <streambuf>
#include <string>

struct MyBuf : std::streambuf
{
    std::string data = "abc";
    MyBuf() { setg(&data[0], &data[0], &data[0] + data.size()); }
};

int main()
{
    MyBuf b;
    std::cout << char(b.sbumpc()) << char(b.sbumpc()) << '\n';   // reads and advances
    std::cout << char(b.sgetc()) << '\n';                        // peeks without advancing
}
