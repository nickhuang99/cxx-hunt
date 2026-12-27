#include <cctype>
#include <compare>
#include <iostream>
#include <string>

int main()
{
    // weak_order:
    // - for integers/floats, same result as strong_order but weaker guarantee
    // - for values that compare equivalent but are distinguishable, returns equivalent
    std::cout << std::boolalpha
              << "weak_order(1, 2) == less      : " << (std::weak_order(1, 2) == std::weak_ordering::less) << '\n'
              << "weak_order(2, 2) == equivalent: " << (std::weak_order(2, 2) == std::weak_ordering::equivalent) << '\n'
              << "weak_order(3, 2) == greater   : " << (std::weak_order(3, 2) == std::weak_ordering::greater) << '\n'
              << "strong_order(1, 2) == less    : " << (std::strong_order(1, 2) == std::strong_ordering::less) << '\n';

    // equivalent != equal for weak ordering: compare two strings that
    // differ only in case (custom weak ordering using lowercase)
    auto weak_cmp = [](const std::string& a, const std::string& b) {
        std::string la = a, lb = b;
        for (char& c : la) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        for (char& c : lb) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return la <=> lb;
    };
    std::cout << "weak_cmp(\"Abc\", \"aBC\") == equivalent : "
              << (weak_cmp("Abc", "aBC") == 0) << '\n'
              << "weak_cmp(\"abc\", \"abd\") == less       : "
              << (weak_cmp("abc", "abd") < 0) << '\n';
}
