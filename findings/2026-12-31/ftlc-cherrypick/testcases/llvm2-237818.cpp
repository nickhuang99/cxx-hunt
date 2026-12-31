#include <cassert>
int f(int move, int row) {
  assert(move == 1 || move == 2
         || (row >= 0 && row < 19));
  return row;
}
int main(int argc, char **) { return f(argc + 5, -1); }
