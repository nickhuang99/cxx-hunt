struct S {
  long long v;
  ~S();
};
S::~S() {}

// Element type has a non-trivial destructor => delete[] lowers through
// ItaniumCXXABI::readArrayCookieImpl.
__attribute__((no_sanitize("address")))
void del(S *p) { delete[] p; }

// Replaceable operator new + runtime element count => InitializeArrayCookie.
__attribute__((no_sanitize("address")))
S *make(long n) { return new S[n]; }

int main() {
  S *p = make(4);
  del(p);
  return 0;
}
