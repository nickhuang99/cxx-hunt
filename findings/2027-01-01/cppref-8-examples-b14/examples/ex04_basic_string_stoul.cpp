#include <iostream>
#include <string>
#include <stdexcept>

int main()
{
    std::string s = "1234abc";
    std::size_t pos = 0;
    unsigned long a = std::stoul(s, &pos);          // (1) base 10 by default
    std::cout << "stoul(\"" << s << "\") = " << a << ", pos = " << pos << '\n';

    unsigned long b = std::stoul("0xFF", nullptr, 0);   // base 0 -> auto-detect
    std::cout << "stoul(\"0xFF\", base 0) = " << b << '\n';

    unsigned long long c = std::stoull("18446744073709551615");
    std::cout << "stoull(max) = " << c << '\n';

    try {
        (void)std::stoul("not a number");
    } catch (const std::invalid_argument&) {
        std::cout << "invalid_argument for non-numeric input\n";
    }
}
