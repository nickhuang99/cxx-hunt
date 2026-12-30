// 10 std::begin / std::cbegin (C++11 / cbegin C++14): range access on containers, arrays, initializer_list
#include <iterator>
#include <vector>
#include <array>
#include <initializer_list>
#include <cstdio>
#include <type_traits>

int main() {
    std::vector<int> v{1, 2, 3};
    int arr[3] = {4, 5, 6};
    auto it = std::begin(v);
    auto cit = std::cbegin(v);
    auto ab = std::begin(arr);
    auto acb = std::cbegin(arr);
    // cbegin returns const_iterator
    bool ti = std::is_same<decltype(cit), std::vector<int>::const_iterator>::value;
    bool ta = std::is_same<decltype(acb), const int*>::value;
    // const container begin => const_iterator
    const std::vector<int>& cv = v;
    bool tc = std::is_same<decltype(std::begin(cv)), std::vector<int>::const_iterator>::value;
    // std::begin on initializer_list via std::begin(il) — requires variable
    std::initializer_list<int> il{7, 8};
    auto ib = std::begin(il);
    // array of const and non-const
    const int carr[2] = {9, 10};
    auto cb = std::cbegin(carr);
    std::printf("it=%d cit=%d ab=%d acb=%d ti=%d ta=%d tc=%d il=%d cb=%d\n",
                *it, *cit, *ab, *acb, int(ti), int(ta), int(tc), *ib, *cb);
    return 0;
}
