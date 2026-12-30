#include <mdspan>
#include <cstdio>
using P = std::layout_left::mapping<std::extents<int,2,2>>::layout_type;
static_assert(std::is_same_v<P, std::layout_left>);
int main(){ printf("ok\n"); }
