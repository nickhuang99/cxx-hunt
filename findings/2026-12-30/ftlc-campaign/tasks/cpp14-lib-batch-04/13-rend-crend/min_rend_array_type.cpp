// min repro: std::rend(int[3]) returns std::reverse_iterator<int*>
#include <iterator>
#include <type_traits>
int main() {
    int a[3] = {1, 2, 3};
    static_assert(std::is_same<decltype(std::rend(a)), std::reverse_iterator<int*>>::value, "rend(array) type");
    return 0;
}
