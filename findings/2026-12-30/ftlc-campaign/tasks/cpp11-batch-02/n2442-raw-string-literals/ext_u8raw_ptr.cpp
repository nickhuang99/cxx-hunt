#include <cstdio>
#include <type_traits>
int main(){ const char* p = u8R"(hi)"; printf("%zu %d\n", sizeof(u8R"(hi)"), (int)std::is_same<decltype(u8R"(hi)"[0]), char>::value); (void)p; return 0; }
