void g() {
  constexpr int x = 1;
  auto lambda = [] <typename T, int = ((T)x, 0)> {};    // OK
  lambda.operator()<int, 1>();          // OK, does not consider x at all
  lambda.operator()<int>();             // OK, does not odr-use x
  lambda.operator()<const int&>();      // error: odr-uses x from a context where x is not odr-usable
}

void h() {
  constexpr int x = 1;
  auto lambda = [] <typename T> { (T)x; };      // OK
  lambda.operator()<int>();             // OK, does not odr-use x
  lambda.operator()<void>();            // OK, does not odr-use x
  lambda.operator()<const int&>();      // error: odr-uses x from a context where x is not odr-usable
}
