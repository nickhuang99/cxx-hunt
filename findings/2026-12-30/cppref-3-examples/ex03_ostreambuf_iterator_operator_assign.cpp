#include <iostream>
#include <iterator>
#include <sstream>

int main()
{
    std::ostringstream oss;
    std::ostreambuf_iterator<char> out(oss);
    *out = 'h';
    ++out;
    *out = 'i';
    std::cout << oss.str() << '\n'
              << (out.failed() ? "failed" : "ok") << '\n';
}
