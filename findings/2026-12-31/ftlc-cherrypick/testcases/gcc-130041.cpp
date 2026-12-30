
int dtor_count = 0;

struct [[clang::trivial_abi]] S
{
  int val;
  bool alive;
  S (int v) : val (v), alive (true) {}
  S (const S &) = default;
  ~S ()
  {
    alive = false;
    ++dtor_count;
  }
};

int
f (const S s) noexcept
  pre (s.alive && s.val > 0)
{
  return s.val + 1;
}

int
main ()
{
  S a (3);
  if (f (a) != 4 || dtor_count != 1)
    __builtin_abort ();
}

