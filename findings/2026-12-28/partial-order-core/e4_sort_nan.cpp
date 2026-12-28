// std::sort with a comparator that is not a strict weak ordering (NaN):
// [algorithm] requires Compare to establish a strict weak order.
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

int main() {
    std::vector<double> v{1.0, std::numeric_limits<double>::quiet_NaN(), 3.0, 0.5, -2.0, 2.0};
    std::sort(v.begin(), v.end(), [](double a, double b){ return a < b; });
    for (double x : v) std::cout << x << ' ';
    std::cout << "\nis_sorted: " << std::is_sorted(v.begin(), v.end()) << '\n';
}
