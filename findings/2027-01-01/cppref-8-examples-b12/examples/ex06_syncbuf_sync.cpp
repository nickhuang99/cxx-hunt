#include <iostream>
#include <sstream>
#include <syncstream>

int main()
{
    std::stringbuf target;
    std::syncbuf out(&target);
    out.sputn("xyz", 3);

    out.pubsync();                          // calls the protected sync() through basic_streambuf
    std::cout << "after pubsync (default policy): target='" << target.str() << "'\n";

    out.emit();
    std::cout << "after emit:                     target='" << target.str() << "'\n";
}
