#include <iostream>
#include <string>

int main()
{
    using CT = std::char_traits<char>;
    const char s[] = "hello";
    const char* p = CT::find(s, 5, 'l');
    std::cout << "find('l') index = " << (p - s) << '\n'
              << "find('z') == nullptr: " << std::boolalpha << (CT::find(s, 5, 'z') == nullptr) << '\n';
}
