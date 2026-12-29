// P2128R6: multidimensional subscript operator (operator[] with >1 parameter)
struct Matrix {
  int v[2][3] = { {1, 2, 3}, {4, 5, 6} };
  int operator[](int r, int c) const { return v[r][c]; }
  int& operator[](int r, int c) { return v[r][c]; }
};
struct S { int operator[](int a, int b) const { return a * 10 + b; } };
int main() {
  Matrix m;
  m[1, 2] = 9;
  const Matrix& cm = m;
  S s;
  int i = 1, j = 2;
  int r = cm[1, 2] + cm[0, 1] + s[1, 2] + s[i, j];
  return (r == 11 + 12 + 12 && m[1, 2] == 9) ? 0 : 1;
}
