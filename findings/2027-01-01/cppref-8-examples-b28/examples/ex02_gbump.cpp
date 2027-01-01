#include <iostream>
#include <streambuf>
#include <string>

struct MyBuf : std::streambuf
{
    std::string data = "abcdef";
    MyBuf() { setg(&data[0], &data[0], &data[0] + data.size()); }
    // gbump is protected: expose it from a derived class
    void skip(int n) { gbump(n); }
};

int main()
{
    MyBuf b;
    std::cout << "first: " << char(b.sbumpc()) << '\n';
    b.skip(2);                               // skip two more characters
    std::cout << "after gbump(2): " << char(b.sbumpc()) << '\n';
}
