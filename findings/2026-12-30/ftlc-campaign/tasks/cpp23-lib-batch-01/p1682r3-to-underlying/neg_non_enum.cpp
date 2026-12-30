// P1682R3 boundary: std::to_underlying requires an enumeration type
#include <utility>
int main() { auto x = std::to_underlying(42); return (int)x; }
