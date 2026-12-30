#include <string_view>
int main(){ std::string_view a="a", b="b"; auto r = a + b; (void)r; return 0; }  // sv+sv NOT added by P2591R5 (would need P2591's operator+ with basic_string only)
