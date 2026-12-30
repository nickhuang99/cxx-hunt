// min repro: make_reverse_iterator(v.end()) must have the same type as v.rbegin()
#include <iterator>
#include <vector>
#include <type_traits>
int main() {
    std::vector<int> v{1, 2, 3};
    static_assert(std::is_same<decltype(std::make_reverse_iterator(v.end())), decltype(v.rbegin())>::value,
                  "make_reverse_iterator(v.end()) must equal v.rbegin() type");
    return 0;
}
