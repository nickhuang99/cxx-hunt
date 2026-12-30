void test1() {
  union  { int a; int b; };
  [&a] { (void)a;}(); // #1
  [&b] { (void)b; }(); // #2
}


void test2() {
  union  { int a; int b; };
  [&] {(void)a;}(); // #1
  [&] {(void)b; }(); // #2
}
