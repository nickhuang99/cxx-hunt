struct Base { };
struct Derived : Base {};
struct S {
  operator Derived() const { return {}; }
};
static_assert(__reference_converts_from_temporary(const Base&, S), "should be true");
int main() {}
