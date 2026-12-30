// 13 std::rend / std::crend (C++14): reverse past-the-end range access
#include <iterator>
#include <vector>
#include <cstdio>
#include <type_traits>

int main() {
    std::vector<int> v{1, 2, 3};
    int arr[3] = {4, 5, 6};
    auto re = std::rend(v);
    auto cre = std::crend(v);
    auto are = std::rend(arr);
    auto acre = std::crend(arr);
    bool tv = std::is_same<decltype(cre), std::vector<int>::const_reverse_iterator>::value;
    bool ta = std::is_same<decltype(acre), std::reverse_iterator<const int*>>::value;
    long long n = std::rend(v) - std::rbegin(v);
    // dangling: rend(arr).base() == arr
    bool base_ok = (std::rend(arr).base() == arr) && (std::crend(arr).base() == arr);
    bool tre = std::is_same<decltype(std::rend(arr)), std::reverse_iterator<int*>>::value;
    std::printf("re=%d cre=%d are=%d acre=%d tv=%d ta=%d n=%lld base=%d tre=%d\n",
                *(re - 1) - 10, *(cre - 1) - 10, *(are - 1) - 10, *(acre - 1) - 10, int(tv), int(ta), n, int(base_ok), int(tre));
    return 0;
}
