// protected basic_ostream::operator=(basic_ostream&&) through derived (C++11) - cppreference example
#include <iostream>
#include <sstream>
#include <utility>
int main() {
    std::ostringstream s;
    s = std::move(std::ostringstream() << 42);   // moved through derived
    std::cout << "s=[" << s.str() << "]\n";
    std::ostringstream a("first");
    std::ostringstream b("second");
    a = std::move(b);
    std::cout << "a_after_move=[" << a.str() << "]\n";
    return 0;
}
