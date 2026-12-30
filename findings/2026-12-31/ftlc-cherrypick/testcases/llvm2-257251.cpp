enum E { a, b };
int main() {
  E e = b;
  unsigned char c{e};
  return c != 1;
}
