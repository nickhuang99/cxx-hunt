#include <iostream>
#include <regex>
#include <string>
#include <utility>

int main()
{
    std::smatch m1, m2;
    std::regex re("([a-z]+)");
    std::string s1 = "alpha", s2 = "beta";
    std::regex_search(s1, m1, re);
    std::regex_search(s2, m2, re);

    std::swap(m1, m2);                     // free swap overload for match_results

    std::cout << "after std::swap: m1='" << m1.str() << "', m2='" << m2.str() << "'\n";
}
