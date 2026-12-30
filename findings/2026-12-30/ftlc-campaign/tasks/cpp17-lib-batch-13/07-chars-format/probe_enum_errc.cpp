// same scoped-enum defect (known #1292) leaks for other prelude enum class types: std::errc
#include <system_error>
#include <cstdio>
int main(){ int x = std::errc::invalid_argument; printf("%d\n", x); return 0; }
