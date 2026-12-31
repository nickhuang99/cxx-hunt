template <typename T> void foo(T *argv) {
  T bar, baz(());
#pragma omp parallel private(argv) reduction(+ : bar, baz[argv])
  ;
}

void bar(char **argv) { foo<char>(argv[0]); }
