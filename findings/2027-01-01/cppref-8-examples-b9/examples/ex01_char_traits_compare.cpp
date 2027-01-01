#include <iostream>
#include <string>

int main()
{
    using CT = std::char_traits<char>;
    const char a[] = "abc";
    const char b[] = "abd";
    std::cout << "compare(abc, abc) = " << CT::compare(a, a, 3) << '\n'
              << "compare(abc, abd) < 0: " << std::boolalpha << (CT::compare(a, b, 3) < 0) << '\n'
              << "compare(abd, abc) > 0: " << (CT::compare(b, a, 3) > 0) << '\n';
}
