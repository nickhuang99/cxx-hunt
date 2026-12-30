#include "info.h"
int use(const INFO *i) { return i ? next(i) != 0 : 0; }
int main(void) { return use(0); }
