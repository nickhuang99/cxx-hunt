// basic_ostream/ostringstream swap (C++11, cppreference example)
#include <iostream>
#include <sstream>
#include <utility>
int main() {
    std::ostringstream s1("hello");
    std::ostringstream s2("bye");
    s1.swap(s2);       // ostringstream public swap
    std::cout << "after swap s1=[" << s1.str() << "] s2=[" << s2.str() << "]\n";
    std::swap(s1, s2);
    std::cout << "after std::swap s1=[" << s1.str() << "]\n";
    return 0;
}
