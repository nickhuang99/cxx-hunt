#include <debugging>
#include <cstdio>
int main(){ bool d = std::is_debugger_present(); printf("run\n"); (void)d; }
