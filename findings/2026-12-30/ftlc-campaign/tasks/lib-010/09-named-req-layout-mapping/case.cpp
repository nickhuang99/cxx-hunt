#include <mdspan>
#include <cstdio>
using M = std::layout_right::mapping<std::extents<int,2,3>>;
static_assert(std::is_same_v<M::layout_type, std::layout_right>);
int main(){ M m{}; printf("%d %d\n", (int)M::extents_type::rank(), (int)m.stride(0)); }
