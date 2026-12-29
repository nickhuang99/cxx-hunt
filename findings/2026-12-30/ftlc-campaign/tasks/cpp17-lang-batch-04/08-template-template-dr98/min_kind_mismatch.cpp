template <int> struct SI {};
template <template <class> class P> struct X {};
X<SI> x;
int main() { return 0; }
