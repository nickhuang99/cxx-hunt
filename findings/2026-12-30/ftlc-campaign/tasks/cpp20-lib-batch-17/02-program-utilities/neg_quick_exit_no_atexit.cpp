// neg: at_quick_exit handler must NOT run on std::exit (only on quick_exit); probe that ordering holds
#include <cstdlib>
#include <iostream>
static void q() { std::cout << "BAD_quick_handler_ran\n"; }
int main() { std::at_quick_exit(q); std::exit(0); return 0; }
