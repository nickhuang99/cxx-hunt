void foo() {
  typename <> bar;
#pragma acc parallel reduction(max: bar)
  ;
}
