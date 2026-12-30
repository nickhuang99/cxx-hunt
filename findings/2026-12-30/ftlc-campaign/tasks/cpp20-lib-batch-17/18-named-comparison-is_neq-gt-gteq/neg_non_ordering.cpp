// neg: is_gt on an int is ill-formed
#include <compare>
int main() { bool b = std::is_gt(1); (void)b; return 0; }
