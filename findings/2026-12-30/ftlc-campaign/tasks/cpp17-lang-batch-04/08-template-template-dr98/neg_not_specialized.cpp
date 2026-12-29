// negative companion: a template-template argument that does NOT match the parameter kind.
// C++17 [temp.arg.template]: a non-type template (template <int> class) cannot be the argument
// for a type template parameter (template <class> class).
// Expected: compile error on all three compilers.
template <int> struct SI {};
template <template <class> class P> struct X { static int tag() { return 1; } };

int main() {
    X<SI> x;
    return x.tag();
}
