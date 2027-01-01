#include <iostream>
#include <sstream>
#include <syncstream>

int main()
{
    std::stringbuf target;

    // (1) default: no wrapped streambuf, emit-on-sync false
    std::syncbuf a;
    std::cout << std::boolalpha
              << "default: get_wrapped() == nullptr: " << (a.get_wrapped() == nullptr) << '\n';

    // (2)/(3) with a wrapped streambuf
    std::syncbuf b(&target);
    b.sputn("hi", 2);
    std::cout << "b.get_wrapped() == &target: " << (b.get_wrapped() == &target) << '\n'
              << "target before emit: '" << target.str() << "'\n";
    b.emit();
    std::cout << "target after emit:  '" << target.str() << "'\n";

    // (4) move constructor: the source is left with no wrapped stream
    std::syncbuf c(std::move(b));
    std::cout << "after move: c.get_wrapped() == &target: " << (c.get_wrapped() == &target) << '\n'
              << "after move: b.get_wrapped() == nullptr: " << (b.get_wrapped() == nullptr) << '\n';
}
