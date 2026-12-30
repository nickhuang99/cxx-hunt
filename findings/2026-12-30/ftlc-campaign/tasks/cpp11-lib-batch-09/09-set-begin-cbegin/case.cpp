// std::set::begin / std::set::cbegin (C++11, container/set/begin)
#include <set>
#include <iterator>
#include <type_traits>
#include <cstdio>
int main() {
    std::set<int> s = {5, 2, 8, 2, 1};
    std::set<int>::iterator it = s.begin();
    printf("begin=%d size=%zu\n", *it, s.size());
    std::set<int>::const_iterator cit = s.cbegin();
    printf("cbegin=%d same=%d\n", *cit, (int)(cit == s.begin()));
    static_assert(std::is_same<decltype(s.cbegin()), std::set<int>::const_iterator>::value, "cbegin const_iterator");
    static_assert(std::is_same<decltype(s.begin()), std::set<int>::iterator>::value, "begin iterator");
    const std::set<int>& cs = s;
    printf("const_begin=%d\n", *cs.begin());
    // erase(iterator) via begin, then new begin is the next key
    s.erase(s.begin());
    printf("after_erase_begin=%d\n", *s.begin());
    int sum = 0;
    for (std::set<int>::const_iterator i = s.cbegin(); i != s.cend(); ++i) sum += *i;
    printf("sum=%d\n", sum);
    std::set<int> empty;
    printf("empty_begin_eq_end=%d\n", (int)(empty.begin() == empty.end()));
    return 0;
}
