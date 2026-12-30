/* #embed reads the first 3 bytes of this file: '/', '*', ' ' = 47, 42, 32. So a = {47, 42, 32, 9},
   then [1] = 0 overrides a[1] (C23 6.10.4, 6.7.11): a = {47, 0, 32, 9}; grows(2147483605) = 1.
   Correct output: "47 0 32 9" and "1". clang (all -O levels) makes a = {47, 42, 32, 0}: the 0 replaces the 9. */
int printf(const char *, ...);
static int grows(int x) { return x + 1 > x; }
int main(void) {
  int a[] = {
#embed __FILE__ limit(3)
  , 9, [1] = 0 };
  printf("%d %d %d %d\n", a[0], a[1], a[2], a[3]);
  printf("%d\n", grows(2147483605 + a[1]));
  return 0;
}
