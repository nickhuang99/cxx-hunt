// std::uses_allocator<std::flat_multimap<...>, Allocator> (P0429R9, [flat.multimap.defn])
// Standard: specialization is bool_constant<uses_allocator_v<KeyContainer, Allocator>
//                                      && uses_allocator_v<MappedContainer, Allocator>>.
// With default containers (std::vector<int>, std::vector<int>) and std::allocator<int>,
// this must be true.
#include <flat_map>
#include <flat_set>
#include <memory>
#include <cstdio>
int main() {
    using T = std::flat_multimap<int, int>;
    using A = std::allocator<int>;
    std::printf("flat_multimap=%d flat_map=%d flat_set=%d flat_multiset=%d\n",
                (int)std::uses_allocator<T, A>::value,
                (int)std::uses_allocator<std::flat_map<int, int>, A>::value,
                (int)std::uses_allocator<std::flat_set<int>, A>::value,
                (int)std::uses_allocator<std::flat_multiset<int>, A>::value);
    return std::uses_allocator<T, A>::value ? 0 : 1;
}
