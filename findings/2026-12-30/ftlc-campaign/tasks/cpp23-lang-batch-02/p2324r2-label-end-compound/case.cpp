// P2324R2: labels at the end of compound statements
void v(int x) {
  if (x > 0) goto done;
  x = 7;
done:
}
int g(int x) {
  switch (x) {
    case 0: goto out;
    default: x++;
out:
  }
  return x;
}
int main() {
  v(1); v(0);
  return (g(0) == 0 && g(5) == 6) ? 0 : 1;
}
