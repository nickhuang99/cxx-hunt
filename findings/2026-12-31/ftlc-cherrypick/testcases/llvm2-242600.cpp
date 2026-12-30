// clang -fopenmp -fopenmp-enable-irbuilder %s
void foo(void) {
    #pragma omp for
    ;
}
