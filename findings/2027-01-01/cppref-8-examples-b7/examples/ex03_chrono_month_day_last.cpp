#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;
    month_day_last mdl(February);
    std::cout << "month_day_last(February) = " << mdl << '\n'
              << "month() = " << unsigned(mdl.month()) << '\n';
    std::cout << "equal to February/last: " << std::boolalpha
              << (mdl == February / last) << '\n';
}
