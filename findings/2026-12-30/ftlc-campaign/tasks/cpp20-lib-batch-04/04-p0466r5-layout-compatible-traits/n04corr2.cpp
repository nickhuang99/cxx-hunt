#include <type_traits>
#include <cstdio>
struct F{int a;int b;}; struct G{int x;int y;};
int main(){ printf("%d %d\n",(int)std::is_corresponding_member(&F::a,&G::x),(int)std::is_pointer_interconvertible_with_class(&F::a)); }
