#include <iostream>
#include <string>

int main()
{
    using CT = std::char_traits<char>;
    char buf[] = "abcdef";
    CT::move(buf + 1, buf, 4);       // overlapping move is well-defined: "aabcd" + "f"
    buf[6] = '\0';
    std::cout << "after move: " << buf << '\n';
}
