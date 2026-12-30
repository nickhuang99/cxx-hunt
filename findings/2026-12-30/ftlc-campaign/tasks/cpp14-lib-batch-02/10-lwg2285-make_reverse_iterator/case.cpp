#include <iterator>
#include <vector>
#include <list>
#include <algorithm>
#include <cstdio>

int main() {
    std::vector<int> v{1, 2, 3, 4};
    auto r = std::make_reverse_iterator(v.end());
    std::printf("first=%d ", *r);
    ++r;
    std::printf("second=%d ", *r);
    auto rend = std::make_reverse_iterator(v.begin());
    // distance of the reverse range
    std::printf("dist=%ld ", (long)std::distance(r, rend));

    // list (bidirectional, no random access)
    std::list<int> l{10, 20, 30};
    auto rl = std::make_reverse_iterator(l.end());
    std::printf("list=%d,%d ", *rl, *std::next(rl));

    // use with reverse iterators in algorithms: copy reversed into a buffer via reverse_iterator range
    std::vector<int> out(v.rbegin(), v.rend());   // std::reverse_iterator base behaviour
    std::vector<int> out2;
    std::copy(std::make_reverse_iterator(v.end()), std::make_reverse_iterator(v.begin()),
              std::back_inserter(out2));
    std::printf("copy=");
    for (int x : out2) std::printf("%d", x);
    std::printf(" eq=%d ", int(out == out2));

    // pointer as base iterator
    int arr[3] = {7, 8, 9};
    auto rp = std::make_reverse_iterator(arr + 3);
    std::printf("arr=%d,%d base=%d\n", *rp, *std::next(rp), *(rp.base() - 1));
    return 0;
}
