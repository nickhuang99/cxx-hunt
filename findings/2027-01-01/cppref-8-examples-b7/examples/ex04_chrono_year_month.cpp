#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;
    year_month ym(year{2027}, month{1});
    std::cout << "year_month(2027, 1) = " << ym << '\n';
    std::cout << "ok: " << std::boolalpha << ym.ok() << '\n';
    std::cout << "equal to 2027y/January: " << (ym == 2027y / January) << '\n';
}
