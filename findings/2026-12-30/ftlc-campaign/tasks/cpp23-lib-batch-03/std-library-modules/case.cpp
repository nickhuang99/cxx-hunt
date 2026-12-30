// P2465R3 Standard Library Modules: `import std;`
import std;
int main(){
  std::vector<int> v{1,2,3};
  int s = 0; for (int x : v) s += x;
  std::println("sum={}", s);
  return 0;
}
