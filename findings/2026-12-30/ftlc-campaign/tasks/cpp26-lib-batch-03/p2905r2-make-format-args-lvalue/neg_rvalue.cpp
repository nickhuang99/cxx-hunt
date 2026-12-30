#include <format>
#include <string>
int main(){ auto st = std::make_format_args(std::string("tmp")); (void)st; return 0; } // P2905R2: rvalue argument must be rejected (not tuple of lvalue refs)
