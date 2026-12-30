#include <tuple>
#include <cstdio>
int main(){ std::printf("%d\n", (int)sizeof(std::tuple_element_t<0, int>)); return 0; }
