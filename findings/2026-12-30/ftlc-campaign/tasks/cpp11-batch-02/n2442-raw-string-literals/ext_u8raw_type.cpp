#include <cstdio>
#include <type_traits>
int main(){ auto s = u8R"(hi)"; printf("%d %d\n", (int)is_same<decltype(s[0]), char>::value, (int)is_same<decltype(s[0]), char8_t>::value); return 0; }
