// neg1: chars_format is a scoped enum -> no implicit conversion from int or to int
#include <charconv>
int main(){ std::chars_format f = 1; (void)f; return 0; }
