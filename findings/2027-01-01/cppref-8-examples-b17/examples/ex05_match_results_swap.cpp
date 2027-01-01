#include <iostream>
#include <regex>
#include <string>

int main()
{
    std::smatch m1, m2;
    std::regex re("([a-z]+)");
    std::string s1 = "hello", s2 = "world";
    std::regex_search(s1, m1, re);
    std::regex_search(s2, m2, re);

    m1.swap(m2);                           // exchange the shared states

    std::cout << "after swap: m1='" << m1.str() << "', m2='" << m2.str() << "'\n";
}
