__attribute__((access(read_only_junk, 1))) void f1(char *p);
__attribute__((access(nonesense, 1))) void f2(char *p);
__attribute__((access(read_onlx, 1))) void f3(char *p);