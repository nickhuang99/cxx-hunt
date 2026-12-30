// N4259 — std::uncaught_exceptions(). Counts nested in-flight exceptions in destructors.
#include <exception>
#include <cstdio>
#include <stdexcept>
#include <string>

static int n_normal = -1, n_throw = -1, n_nested = -1, n_catch = -1, n_deprecated = -1;

struct Probe {
  int* slot;
  explicit Probe(int* s) : slot(s) {}
  ~Probe() { *slot = std::uncaught_exceptions(); }
};

int main() {
  { Probe p(&n_normal); }  // 0
  try {
    Probe p(&n_throw);
    throw std::runtime_error("boom");
  } catch (const std::runtime_error&) {}
  try {
    Probe outer(&n_throw);
    try {
      Probe inner(&n_nested);
      throw std::runtime_error("inner");
    } catch (...) {
      Probe p(&n_catch);  // inside the inner catch (one exception active)
      throw;              // rethrow while still inside a handler
    }
  } catch (...) {}
  {
    // deprecated uncaught_exception() is a bool: compare its agreement with the counter
    struct D { int* s; ~D() { *s = std::uncaught_exception() ? 1 : 0; } } d{&n_deprecated};
  }
  // counter is back to 0 after all handlers finished
  int after = std::uncaught_exceptions();
  std::printf("normal=%d throw=%d nested=%d catch=%d after=%d deprecated=%d\n",
              n_normal, n_throw, n_nested, n_catch, after, n_deprecated);
  return 0;
}
