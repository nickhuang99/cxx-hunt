
int dtors = 0;

struct [[clang::trivial_abi]] S {
  int x = 1;
  ~S () { ++dtors; }
};

struct Base {
  __attribute__((noipa)) Base (S) {}
};

struct Derived : Base {
  using Base::Base;
};

int main ()
{
  S s;
  Derived d (s);
  if (dtors != 1)
    __builtin_abort ();
}
