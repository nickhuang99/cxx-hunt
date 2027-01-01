#include <iostream>
#include <regex>
#include <string>

int main()
{
    const std::string s = "hello world";
    std::smatch m;
    std::regex_search(s, m, std::regex("(\\w+) (\\w+)"));

    // compare() compares the matched substring with a string / another sub_match
    std::cout << "compare(\"hello\") == 0: " << (m[1].compare("hello") == 0) << '\n'
              << "compare(\"world\") < 0:  " << (m[1].compare("world") < 0) << '\n'
              << "m[1].str(): " << m[1].str() << '\n';
}
