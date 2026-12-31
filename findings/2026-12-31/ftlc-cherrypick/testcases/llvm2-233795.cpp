template <int I>
void foo() = ^{
#pragma omp parallel loop collapse(I)
  for (int i = 0; i < 2; i++)
    ;
}
