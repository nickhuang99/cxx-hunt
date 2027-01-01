#include <iostream>
#include <regex>
#include <string>

int main()
{
    std::string s = "a1 b22 c333";
    std::regex re("([a-z])(\\d+)");

    // the constructor takes a character range, a regex and the sub-match index:
    // 1 = first capture group of every match
    std::sregex_token_iterator it(s.begin(), s.end(), re, 1);
    std::sregex_token_iterator end;
    std::cout << "group 1 tokens: ";
    for (; it != end; ++it)
        std::cout << *it << ' ';
    std::cout << '\n';

    // -1 = the unmatched parts between the matches
    std::sregex_token_iterator jt(s.begin(), s.end(), re, -1);
    std::cout << "unmatched parts: ";
    for (; jt != end; ++jt)
        std::cout << '[' << *jt << ']';
    std::cout << '\n';
}
