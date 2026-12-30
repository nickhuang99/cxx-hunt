extern "C" void abort ();
int moves;
struct P
{
  P (int) {}
  P (P &&) { ++moves; }
};
bool c = true;
struct M { P m = (0, c ? P (1) : P (2)); };
int main ()
{
  M x;
  if (moves != 0)
    abort ();
}
