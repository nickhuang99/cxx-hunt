#include <iostream>
#include <sstream>
#include <syncstream>

int main()
{
    std::stringbuf target;
    std::osyncstream os(&target);          // os wraps its own basic_syncbuf around target
    os << "hello";                         // buffered in the syncbuf, not yet in target

    std::cout << "before emit: target='" << target.str() << "'\n";
    os.rdbuf()->emit();                    // rdbuf() returns the underlying basic_syncbuf*
    std::cout << "after emit:  target='" << target.str() << "'\n";
}
