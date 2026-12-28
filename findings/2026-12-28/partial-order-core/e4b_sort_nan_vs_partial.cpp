// The std::sort-with-NaN "is_sorted=1 but wrong" result vs sorting with <=>
#include <algorithm>
#include <cmath>
#include <compare>
#include <iostream>
#include <limits>
#include <vector>
int main(){
    std::vector<double> v{1.0, std::numeric_limits<double>::quiet_NaN(), 3.0, 0.5, -2.0, 2.0};
    auto w = v;
    std::sort(w.begin(), w.end(), [](double a, double b){ return a < b; });
    std::cout << "sort with a<b : ";
    for (double x : w) std::cout << x << ' ';
    std::cout << " is_sorted=" << std::is_sorted(w.begin(), w.end()) << '\n';
    // std::ranges::less on doubles uses < (same problem); a total-order comparator fixes it
    std::sort(v.begin(), v.end(), [](double a, double b){ return std::strong_order(a, b) < 0; });
    std::cout << "sort with strong_order: ";
    for (double x : v) std::cout << x << ' ';
    std::cout << " is_sorted=" << std::is_sorted(v.begin(), v.end()) << '\n';
}
