void f(unsigned x) {
  __asm__("\tXR %[\x68\x68],%[z]\n"
      : [\u{c7}\u{c7}] "=r"(x));
}
