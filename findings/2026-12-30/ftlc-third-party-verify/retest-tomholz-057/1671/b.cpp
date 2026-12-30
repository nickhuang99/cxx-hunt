#include "h.h"
template <class P> int g(P p) { return p(32); }
int main() { return g(is_space); }
