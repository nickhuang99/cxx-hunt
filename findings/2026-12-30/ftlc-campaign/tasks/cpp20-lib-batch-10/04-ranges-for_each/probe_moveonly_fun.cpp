#include <algorithm>
#include <ranges>
#include <cstdio>
struct F { F()=default; F(const F&)=delete; F(F&&)=default; void operator()(int) const {} };
template<class T> concept HasForEach = requires(int* p,T&& f) {std::ranges::for_each(p,p,static_cast<T&&>(f));};
template<class T> concept HasForEachN = requires(int* p,T&& f) {std::ranges::for_each_n(p,1,static_cast<T&&>(f));};
int main(){ std::printf("%d %d\n", HasForEach<F>, HasForEachN<F>); }
