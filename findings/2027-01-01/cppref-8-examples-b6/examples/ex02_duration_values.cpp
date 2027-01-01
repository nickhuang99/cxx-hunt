#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;

    // duration_values<Rep> provides zero()/min()/max() for the representation type
    std::cout << "duration_values<int>::zero() = " << duration_values<int>::zero() << '\n'
              << "duration_values<int>::min()  = " << duration_values<int>::min() << '\n'
              << "duration_values<int>::max()  = " << duration_values<int>::max() << '\n';

    // duration::zero()/min()/max() forward to these
    std::cout << "milliseconds::zero().count() = " << milliseconds::zero().count() << '\n';
}
