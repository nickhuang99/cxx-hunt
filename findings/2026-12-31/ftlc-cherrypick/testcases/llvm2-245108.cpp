template <typename T> void foo() {
#pragma acc atomic
  int i;
  i = 42;
}

void bar() { foo<int>(); }
