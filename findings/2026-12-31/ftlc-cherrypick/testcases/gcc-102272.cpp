int bar();

void foo() {
  char data[bar()];
  [&](auto *ptr) { data; };
}
