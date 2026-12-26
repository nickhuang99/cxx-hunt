#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;
    // the 2nd Tuesday of December 2026
    const weekday_indexed wi{Tuesday, 2};
    const year_month_weekday ymw{2026y, December, wi};
    std::cout << ymw << '\n';   // 2026/Dec/Tue[2]
}
