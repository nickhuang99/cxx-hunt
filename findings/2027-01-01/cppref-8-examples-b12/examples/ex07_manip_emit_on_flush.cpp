#include <iostream>
#include <sstream>
#include <syncstream>

int main()
{
    std::stringbuf target;
    std::osyncstream os(&target);
    os << "noemit_on_flush text" << std::noemit_on_flush << std::flush;
    std::cout << "default: target empty: " << std::boolalpha << target.str().empty() << '\n';

    os << std::emit_on_flush << std::flush;   // now a flush emits
    std::cout << "after emit_on_flush + flush: target='" << target.str() << "'\n";
}
