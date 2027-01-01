#include <fstream>
#include <iostream>

// override overflow to observe how a custom streambuf flushes its put area
struct OutBuf : std::streambuf
{
    int count = 0;
    int overflow(int ch) override
    {
        ++count;                           // no real device: count flushes
        return ch;
    }
};

int main()
{
    OutBuf b;
    std::ostream os(&b);
    os << "hello";                         // characters go through sputc/overflow
    os.flush();
    std::cout << "overflow calls > 0: " << (b.count > 0) << '\n';
}
