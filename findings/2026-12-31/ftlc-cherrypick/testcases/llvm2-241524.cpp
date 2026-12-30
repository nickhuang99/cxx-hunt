void f(unsigned x) {
  __asm__("\tXR %[\x68\x68\x68],%[z]"
      : [\u{c7}\u{c7}\u{c7}] "=r"(x));
}
