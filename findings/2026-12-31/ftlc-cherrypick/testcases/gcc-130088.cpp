extern "C" void abort ();
int moves;
struct P
{
  P () {}
  P (const P &) {}
  P (P &&) { ++moves; }
};
P f ()
{
  try { throw P (); }
  catch (P e) { return e; }
}
int main ()
{
  P x = f ();
  if (moves != 1)
    abort ();
}
