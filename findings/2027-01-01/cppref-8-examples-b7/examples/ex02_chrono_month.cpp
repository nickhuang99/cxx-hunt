#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;
    month m(4);
    std::cout << "month(4) = " << m << '\n';
    std::cout << "ok: " << std::boolalpha << m.ok() << '\n';
    month bad(13);
    std::cout << "month(13).ok() = " << bad.ok() << '\n';
    std::cout << "unsigned(m) = " << unsigned(m) << '\n';
}
