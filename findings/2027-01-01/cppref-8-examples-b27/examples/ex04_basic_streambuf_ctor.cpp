#include <iostream>
#include <streambuf>
#include <string>

struct MyBuf : std::streambuf
{
    std::string data = "abc";
    MyBuf() { setg(&data[0], &data[0], &data[0] + data.size()); }
    MyBuf(const MyBuf& rhs) : std::streambuf(rhs), data(rhs.data) {}
};

int main()
{
    MyBuf a;
    MyBuf b(a);                           // copy constructor copies the buffer state
    std::cout << "copied data: " << b.data << '\n'
              << "first char via sbumpc: " << b.sbumpc() << '\n';
}
