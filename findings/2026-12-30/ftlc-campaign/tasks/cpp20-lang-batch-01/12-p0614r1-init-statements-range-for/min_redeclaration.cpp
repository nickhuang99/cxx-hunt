// minimal repro: range-declaration redeclares the init-statement variable — ill-formed per [stmt.ranged]
#include <vector>
int main() { std::vector<int> v{1}; for (int x = 0; int x : v) {} return 0; }
