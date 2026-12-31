void g() {
  constexpr int x = 1;
  auto lambda = [] <typename T, int = ((T)x, 0)> {};
  lambda.operator()<int, 1>();
}
int main() { g(); }
