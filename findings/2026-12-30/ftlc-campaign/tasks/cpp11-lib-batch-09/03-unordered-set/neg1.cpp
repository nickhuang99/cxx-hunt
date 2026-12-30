// neg1: invalid hash functor (operator() takes double, not key_type int) -> gcc/clang reject via static_assert
#include <unordered_set>
#include <cstddef>
#include <cstdio>
struct Bad { size_t operator()(double) const { return 20; } };
int main() {
    std::unordered_set<int,Bad> s;
    s.insert(20);
    printf("size=%zu\n", s.size());
    return 0;
}
