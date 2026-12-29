// P0001R1: Remove deprecated use of the register keyword (C++17)
// [dcl.stc] / [diff.cpp14.dcl.dcl] p1: a declaration using 'register' is ill-formed in C++17;
// "The specifier can simply be removed to retain the original meaning."
// gcc: warning (error with -pedantic-errors); clang: error by default; ftlc: accepted silently.
int main(){ register int x = 1; return x - 1; }
