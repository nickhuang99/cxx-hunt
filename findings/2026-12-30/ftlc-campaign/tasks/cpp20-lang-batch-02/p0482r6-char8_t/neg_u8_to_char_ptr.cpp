// P0482R6 counter-example: in C++20 u8"..." is `const char8_t[N]`, which does
// NOT implicitly convert to `const char*`.  All three compilers should reject.
int main() {
    const char* p = u8"abc";   // error in C++20: char8_t[] -> char* is invalid
    (void)p;
    return 0;
}
