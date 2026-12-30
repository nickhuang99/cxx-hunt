// negative probe: std::quoted requires a string type, not int
#include <iomanip>
#include <sstream>
int main() { int x = 1; std::ostringstream os; os << std::quoted(x); return 0; }
