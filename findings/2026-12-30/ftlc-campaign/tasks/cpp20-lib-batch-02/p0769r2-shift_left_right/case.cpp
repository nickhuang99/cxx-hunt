#include <algorithm>
#include <vector>
#include <string>
#include <iostream>

int main() {
    std::vector<int> v{1,2,3,4,5};
    auto a = std::shift_left(v.begin(), v.end(), 2);   // returns new end
    std::cout << "left_newsize=" << int(a - v.begin()) << " data=";
    for (int x : v) std::cout << x;
    auto b = std::shift_right(v.begin(), a, 2);        // returns new beginning
    std::cout << " right_off=" << int(b - v.begin()) << " data=";
    for (int x : v) std::cout << x;

    std::string s = "abcdef";
    auto e = std::shift_left(s.begin(), s.end(), 2);
    std::cout << " str=" << std::string(s.begin(), e);

    std::vector<int> w{1,2,3};
    auto e2 = std::shift_left(w.begin(), w.end(), 10);  // n >= size -> returns last
    auto b2 = std::shift_right(w.begin(), w.end(), 10);
    std::cout << " big=" << (e2 == w.end()) << (b2 == w.begin()) << "\n";
    return 0;
}
