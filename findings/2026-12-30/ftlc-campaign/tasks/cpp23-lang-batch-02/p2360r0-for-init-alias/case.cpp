// P2360R0: extend init-statement (of for loop) to allow alias-declaration
int main() {
  int sum = 0;
  for (using T = int; true; ) { T x = 41; sum += x + 1; break; }
  if (using U = int; sum == 42) sum += 1;
  switch (using V = int; sum) { case 43: sum += 1; break; default: break; }
  return (sum == 44) ? 0 : 1;
}
