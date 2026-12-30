// 11 std::rbegin / std::crbegin (C++14): reverse range access on containers and built-in arrays
#include <iterator>
#include <vector>
#include <array>
#include <cstdio>
#include <type_traits>

int main() {
    std::vector<int> v{1, 2, 3};
    int arr[3] = {4, 5, 6};
    auto rb = std::rbegin(v);
    auto crb = std::crbegin(v);
    auto arb = std::rbegin(arr);
    auto acrb = std::crbegin(arr);
    bool tv = std::is_same<decltype(crb), std::vector<int>::const_reverse_iterator>::value;
    bool ta = std::is_same<decltype(acrb), std::reverse_iterator<const int*>>::value;
    // distance matches size
    long long d = std::rend(v) - std::rbegin(v);
    // array rbegin yields reverse_iterator<int*>
    bool tb = std::is_same<decltype(arb), std::reverse_iterator<int*>>::value;
    // vector::reverse_iterator is std::reverse_iterator<iterator>
    bool tvi = std::is_same<std::vector<int>::reverse_iterator,
                            std::reverse_iterator<std::vector<int>::iterator>>::value;
    std::printf("rb=%d crb=%d arb=%d acrb=%d tv=%d ta=%d d=%lld tb=%d tvi=%d\n",
                *rb, *crb, *arb, *acrb, int(tv), int(ta), d, int(tb), int(tvi));
    return 0;
}
