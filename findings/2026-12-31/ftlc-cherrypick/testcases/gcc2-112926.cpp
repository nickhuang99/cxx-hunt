[=] {
  using type = decltype((x)); // should be int& not const int&
  using type = int&;
};