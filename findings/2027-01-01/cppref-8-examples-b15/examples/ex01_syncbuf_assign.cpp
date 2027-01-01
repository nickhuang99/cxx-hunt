#include <iostream>
#include <sstream>
#include <syncstream>

int main()
{
    std::stringbuf t1, t2;
    std::syncbuf a(&t1), b(&t2);

    a.sputn("from-a", 6);
    a = std::move(b);          // emits a's pending output to t1, then move-assigns from b

    std::cout << "t1 (a's old target, emitted by operator=): '" << t1.str() << "'\n";
    std::cout << std::boolalpha
              << "a.get_wrapped() == &t2: " << (a.get_wrapped() == &t2) << '\n'
              << "b.get_wrapped() == nullptr: " << (b.get_wrapped() == nullptr) << '\n';
}
