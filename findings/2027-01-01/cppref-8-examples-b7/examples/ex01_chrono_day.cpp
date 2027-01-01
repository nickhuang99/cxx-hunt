#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;
    day d(15);
    std::cout << "day(15) = " << d << '\n';
    std::cout << "ok: " << std::boolalpha << d.ok() << '\n';
    day bad(0);          // out of range but still constructible
    std::cout << "day(0).ok() = " << bad.ok() << '\n';
    std::cout << "unsigned(d) = " << unsigned(d) << '\n';
}
