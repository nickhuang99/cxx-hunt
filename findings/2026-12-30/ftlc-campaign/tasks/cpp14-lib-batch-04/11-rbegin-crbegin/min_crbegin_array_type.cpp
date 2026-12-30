// min repro: std::crbegin(int[3]) returns std::reverse_iterator<const int*>
#include <iterator>
#include <type_traits>
int main() {
    int a[3] = {1, 2, 3};
    static_assert(std::is_same<decltype(std::crbegin(a)), std::reverse_iterator<const int*>>::value, "crbegin(array) type");
    return 0;
}
