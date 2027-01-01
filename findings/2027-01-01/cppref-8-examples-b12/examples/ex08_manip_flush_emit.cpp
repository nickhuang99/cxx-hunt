#include <iostream>
#include <sstream>
#include <syncstream>

int main()
{
    std::stringbuf target;
    std::osyncstream os(&target);
    os << "flushed and emitted" << std::flush_emit;   // flush then syncbuf->emit()
    std::cout << "target='" << target.str() << "'\n";
}
