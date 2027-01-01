#include <iostream>
#include <sstream>
#include <syncstream>

int main()
{
    std::stringbuf target;
    std::syncbuf out(&target);             // basic_syncbuf<char> wrapping a stringbuf
    out.sputn("abc", 3);
    std::cout << "before emit: target='" << target.str() << "'\n";

    bool ok = out.emit();                  // atomically transmit pending output
    std::cout << "emit() returned " << std::boolalpha << ok << '\n'
              << "after emit:  target='" << target.str() << "'\n";
}
