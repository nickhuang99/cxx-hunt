
int dtors = 0;

struct [[clang::trivial_abi]] S {
  int x = 1;
  ~S () { ++dtors; }
};

int main ()
{
  S s;
  void (*fp) (S) = [] (S) {};
  fp (s);
  if (dtors != 1)
    __builtin_abort ();
}
