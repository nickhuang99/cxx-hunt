#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

int main()
{
    std::stringbuf buf("hello world", std::ios_base::in | std::ios_base::out);
    std::string_view v = buf.view();      // C++20
    std::cout << "view() = '" << v << "' (size " << v.size() << ")\n";

    buf.sputn("!!!", 3);
    std::cout << "after sputn: '" << buf.view() << "'\n";
}
