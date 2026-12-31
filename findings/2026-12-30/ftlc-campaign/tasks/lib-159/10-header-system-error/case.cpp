#include <system_error>
#include <cstdio>
int main(){ std::error_code ec(2, std::generic_category()); std::printf("%d %s\n", ec.value(), ec.category().name()); }
