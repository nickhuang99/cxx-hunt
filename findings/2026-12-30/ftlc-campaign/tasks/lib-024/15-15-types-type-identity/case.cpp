#include <type_traits>
#include <cstdio>
int main(){
  printf("%d %d\n", (int)std::is_same_v<std::type_identity<int>::type, int>,
         (int)std::is_same_v<std::type_identity_t<const int&>, const int&>);
}
