#include <iostream>
#include <string>

int main()
{
    using CT = std::char_traits<char>;
    char buf[6] = "abcde";
    CT::assign(buf, 4, 'z');
    buf[5] = '\0';
    std::cout << "after assign(4, 'z'): " << buf << '\n';
}
