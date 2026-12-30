constexpr void *operator new (__SIZE_TYPE__, void *p) noexcept { return p; }

constexpr int f ()
{
  const int i = 0;
  int *p = new ((int*)&i) int (1);
  return *p;
}

constexpr int i = f ();
