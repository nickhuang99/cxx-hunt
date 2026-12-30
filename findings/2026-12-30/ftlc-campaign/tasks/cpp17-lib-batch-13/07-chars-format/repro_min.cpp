// repro_min: std::chars_format scoped enum must not implicitly convert to int ([dcl.enum]); same root as known #1292
#include <charconv>
int main(){ int x = std::chars_format::fixed; return x; }
