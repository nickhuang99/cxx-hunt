#include <iostream>
#include <sstream>
#include <syncstream>

int main()
{
    std::stringbuf target;
    {
        std::osyncstream os(&target);
        os << "buffered output";
        std::cout << "inside scope: target='" << target.str() << "'\n";
    }   // ~basic_osyncstream emits the syncbuf: pending output now reaches target
    std::cout << "after scope:  target='" << target.str() << "'\n";
}
