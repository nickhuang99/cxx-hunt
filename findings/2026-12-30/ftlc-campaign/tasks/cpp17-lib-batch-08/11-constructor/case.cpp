#include <string>
#include <string_view>
#include <iostream>
#include <stdexcept>
int main() {
    std::string a(3, 'x');
    std::string b("abcdef", 3);
    std::string c("literal");
    std::string d(b.begin() + 1, b.end());
    std::string_view sv("view-like");
    std::string e(sv);                 // (9) explicit StringViewLike ctor (C++17)
    std::string f(sv, 2, 4);           // (10) StringViewLike + pos + count
    std::string g{'i', 'l'};
    std::string h(c);                  // copy
    std::string i(std::move(h));       // move
    std::cout << a << "|" << b << "|" << c << "|" << d << "|" << e << "|" << f << "|" << g << "|" << i << "|" << h.size() << "\n";
    try {
        std::string bad(sv, 99, 1);    // pos > size -> out_of_range
        std::cout << "bad=" << bad.size() << "\n";
    } catch (const std::out_of_range&) {
        std::cout << "oor=1\n";
    }
    std::string fromptr("abcdef", 2);  // (6) ptr + count
    std::string fill(4, 'z');
    std::cout << "fp=" << fromptr << " fill=" << fill << "\n";
    return 0;
}
