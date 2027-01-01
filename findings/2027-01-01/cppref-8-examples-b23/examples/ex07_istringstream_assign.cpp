#include <iostream>
#include <sstream>

int main()
{
    std::istringstream a("10 20"), b;
    b = std::move(a);                      // move assignment

    int x = 0, y = 0;
    b >> x >> y;
    std::cout << "b read: " << x << ' ' << y << '\n';
}
