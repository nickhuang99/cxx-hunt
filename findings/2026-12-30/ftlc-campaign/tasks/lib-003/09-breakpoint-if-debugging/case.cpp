#include <debugging>
#include <cstdio>
int main(){ std::breakpoint_if_debugging(); printf("ok\n"); }
