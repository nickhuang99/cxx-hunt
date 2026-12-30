#include <type_traits>
#include <cstdio>
// P2674R1: std::is_implicit_lifetime
enum E { A }; struct Agg { int x; }; struct NL { NL(); }; union U { int a; float b; };
int main(){ std::printf("%d%d%d%d%d%d%d\n", (int)std::is_implicit_lifetime_v<int>, (int)std::is_implicit_lifetime_v<int[4]>, (int)std::is_implicit_lifetime_v<int[3][4]>, (int)std::is_implicit_lifetime_v<E>, (int)std::is_implicit_lifetime_v<Agg>, (int)std::is_implicit_lifetime_v<NL>, (int)std::is_implicit_lifetime_v<void>); }
