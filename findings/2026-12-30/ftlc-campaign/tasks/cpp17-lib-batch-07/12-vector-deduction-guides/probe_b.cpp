// probe B: braced list whose FIRST element is double, second int — the deduced value_type must be int
// and the 2.0 element must be diagnosed as a narrowing conversion.
#include <vector>
int main() { std::vector v{2.0, 1}; return (int)v.size(); }
