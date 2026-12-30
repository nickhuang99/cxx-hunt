// min repro: std::crend(int[3]) returns std::reverse_iterator<const int*>
#include <iterator>
#include <type_traits>
int main() {
    int a[3] = {1, 2, 3};
    static_assert(std::is_same<decltype(std::crend(a)), std::reverse_iterator<const int*>>::value, "crend(array) type");
    return 0;
}
