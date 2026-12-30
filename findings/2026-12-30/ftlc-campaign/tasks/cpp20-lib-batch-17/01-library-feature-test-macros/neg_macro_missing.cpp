// neg: a library feature-test macro that does not exist (FTP: must be absent, not defined)
#include <version>
#if defined(__cpp_lib_this_macro_does_not_exist)
#error "should never be defined"
#endif
#ifdef __cpp_lib_three_way_comparison
#error "three_way macro IS defined -> this negative probe is EXPECTED to fail compile"
#endif
int main() { return 0; }
