#include <iostream>
#include <regex>
#include <string>

int main()
{
    std::string s = "2027-01-01";
    std::regex re(R"((\d{4})-(\d{2})-(\d{2}))");
    std::smatch m;
    std::regex_match(s, m, re);

    // length(0) is the whole match; length(n) the n-th sub-match
    std::cout << "length(0) = " << m.length(0) << '\n'
              << "length(1) = " << m.length(1) << " (" << m[1].str() << ")\n"
              << "length(2) = " << m.length(2) << " (" << m[2].str() << ")\n"
              << "length(3) = " << m.length(3) << " (" << m[3].str() << ")\n";
}
