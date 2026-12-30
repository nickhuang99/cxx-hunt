struct S {
  int a;
  int b;
  unsigned long long d;
};

struct BF {
  int a : 26;
  int : 38;
  unsigned long long d : 47;
};

unsigned long size = sizeof(S);
int get(BF *p) { return p->a; }
