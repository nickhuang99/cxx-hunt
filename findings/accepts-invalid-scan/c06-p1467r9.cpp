// P1467R9 extended floating-point types ; clang official: No
#include <stdfloat>
int main(){ _Float32 x = 1.0f; return (int)x; }
