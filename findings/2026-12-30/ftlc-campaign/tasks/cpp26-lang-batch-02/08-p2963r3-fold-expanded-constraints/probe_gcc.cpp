#include <cstdio>
#include <type_traits>
template<class T> concept A = std::is_move_constructible_v<T>;
template<class T> concept B = std::is_copy_constructible_v<T>;
template<class T> concept C = A<T> && B<T>;
template<class... T> requires (A<T> && ...) int g(T...) { return 1; }
template<class... T> requires (C<T> && ...) int g(T...) { return 2; }
int main() { std::printf("%d\n", g(1)); return 0; }
