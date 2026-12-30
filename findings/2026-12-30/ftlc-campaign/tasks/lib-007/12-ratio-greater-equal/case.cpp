#include <ratio>
#include <cstdio>
int main(){ using namespace std;
  printf("%d %d %d\n", (int)ratio_greater_equal<ratio<3,2>, ratio<1,1>>::value,
    (int)ratio_greater_equal<ratio<1,2>, ratio<1,2>>::value,
    (int)ratio_greater_equal<ratio<1,3>, ratio<1,2>>::value); }
