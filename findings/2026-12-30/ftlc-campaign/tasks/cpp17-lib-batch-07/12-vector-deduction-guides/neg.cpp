// negative: mixed string literal + std::string cannot deduce a single element type
#include <vector>
#include <string>
int main() { std::vector v{"a", std::string("b")}; (void)v; return 0; }
