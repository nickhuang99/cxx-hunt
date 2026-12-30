auto body = [](auto self, int n) -> int {
  if (n == 0)
    return 1;
  return n * self(self, n - 1);
};
auto wrapper = [](auto self, int n) { return body(self, n); };
int main() {
  // error: function 'operator()<(lambda at <source>:6:16)>' with deduced return type cannot be used before it is defined
  wrapper(wrapper, 5);
}
