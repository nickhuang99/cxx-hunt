#include <ranges>
int main(){ auto r = std::views::repeat(7, -1); (void)r; } // precondition: bound >= 0 (UB if violated)
