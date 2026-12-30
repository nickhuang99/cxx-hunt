// 12 std::end / std::cend (C++11 / cend C++14): past-the-end access on containers, arrays, initializer_list
#include <iterator>
#include <vector>
#include <initializer_list>
#include <cstdio>
#include <type_traits>

int main() {
    std::vector<int> v{1, 2, 3};
    int arr[3] = {4, 5, 6};
    auto e = std::end(v);
    auto ce = std::cend(v);
    auto ae = std::end(arr);
    auto ace = std::cend(arr);
    bool ti = std::is_same<decltype(ce), std::vector<int>::const_iterator>::value;
    bool ta = std::is_same<decltype(ace), const int*>::value;
    // distance(begin, end) == size
    long long n = std::end(v) - std::begin(v);
    // const container => const_iterator
    const std::vector<int>& cv = v;
    bool tc = std::is_same<decltype(std::cend(cv)), std::vector<int>::const_iterator>::value;
    std::initializer_list<int> il{7, 8};
    long long ni = std::end(il) - std::begin(il);
    std::printf("e=%ld ce=%ld ae=%ld ace=%ld ti=%d ta=%d n=%lld tc=%d ni=%lld\n",
                long(e - std::begin(v)), long(ce - std::cbegin(v)),
                long(ae - arr), long(ace - arr), int(ti), int(ta), n, int(tc), ni);
    return 0;
}
