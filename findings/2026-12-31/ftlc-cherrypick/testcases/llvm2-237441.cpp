int foo(int *i) { return 1; };
void bar(char *c[foo((int[]){})]) {}
