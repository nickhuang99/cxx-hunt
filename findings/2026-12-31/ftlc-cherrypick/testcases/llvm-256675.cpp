#define _GNU_SOURCE
#include <fenv.h>
#include <stdio.h>

double f(double goal, double L)
{
  if (goal < 0 || goal >= L) return L; // true when L == 0
  return -goal/L;
}

int main()
{
  feenableexcept(FE_DIVBYZERO);
  volatile double goal = -1.0, L = 0.0;
  printf("%g\n", f(goal, L));
}
