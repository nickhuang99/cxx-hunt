#include <algorithm>
#include <cstdio>

int max(int a, int b) { return a > b ? a : b; }

using namespace std;

int main() {
    double x = 2.5;
    printf("%g\n", double(max(x, 1.5)));
}
