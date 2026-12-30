#include <memory>
int main(){
  auto p = std::addressof();  // addressof requires an argument
  (void)p;
}
