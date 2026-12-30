extern "C" int printf (const char *, ...);
struct S { int i; ~S () { printf ("~S%d ", i); } };
struct Q { const S &r; int i; ~Q () { printf ("~Q%d ", i); } };
int main ()
{
  {
    Q q{S{1}, 2};
  }
  printf ("\n");
}
