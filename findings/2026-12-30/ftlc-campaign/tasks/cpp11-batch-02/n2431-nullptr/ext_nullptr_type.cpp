#include <cstdio>
#include <type_traits>
int main(){ printf("%d\n", (int)std::is_same<decltype(nullptr+1), std::nullptr_t>::value); printf("%ld\n", (long)(nullptr+1)); return 0; }
