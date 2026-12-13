template<typename> struct array;
template<auto variable> using get_type = decltype(variable);
void foo() {
  auto lambda{[](auto variable) {
    using alias = array<get_type<variable>>;
  }};
  lambda(int{});
}
