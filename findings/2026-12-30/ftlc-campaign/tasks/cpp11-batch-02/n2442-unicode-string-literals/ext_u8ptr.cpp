#include <cstdio>
#include <type_traits>
int main(){ const char* p = u8"hi"; printf("%zu %d\n", sizeof(u8"hi"), (int)std::is_same<decltype(u8"hi"[0]), char>::value); (void)p; return 0; }
