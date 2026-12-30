void f(void) {
    const int n = 4;
    #pragma omp unroll partial(n)
      for (int i = 0; i < 10; i++)
        ;
}
