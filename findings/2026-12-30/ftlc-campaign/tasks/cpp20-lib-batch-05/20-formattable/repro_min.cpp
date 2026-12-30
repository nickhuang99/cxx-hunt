#include <format>
int main() { static_assert(std::formattable<int, char>); return 0; }
