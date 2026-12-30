// min repro: std::rbegin(int[3]) returns std::reverse_iterator<int*>
#include <iterator>
#include <type_traits>
int main() {
    int a[3] = {1, 2, 3};
    static_assert(std::is_same<decltype(std::rbegin(a)), std::reverse_iterator<int*>>::value, "rbegin(array) type");
    return 0;
}
