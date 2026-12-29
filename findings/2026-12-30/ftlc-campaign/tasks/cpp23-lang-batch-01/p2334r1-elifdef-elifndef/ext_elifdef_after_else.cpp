#define A 1
int main() {
#if 0
  int r=0;
#else
  int r=1;
#elifdef A
  int r=2;
#endif
  return r;
}
