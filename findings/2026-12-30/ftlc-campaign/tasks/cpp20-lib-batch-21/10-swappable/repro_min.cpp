#include <concepts>
#include <cstdio>
struct TD { ~TD() noexcept(false) {} };   // dtor not noexcept -> destructible<TD> == false
int main() { printf("swappable=%d\n", (int)std::swappable<TD>); }
