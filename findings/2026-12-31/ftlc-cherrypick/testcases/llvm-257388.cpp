long g(long);
long f(long p) {
  __attribute__((musttail)) return g((long){ p });
}
