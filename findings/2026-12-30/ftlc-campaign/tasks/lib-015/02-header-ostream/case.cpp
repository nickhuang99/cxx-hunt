#include <ostream>
#include <sstream>
#include <cstdio>
int main(){
  std::ostringstream o;
  std::ostream& os = o;
  os << 42 << ' ' << 3.5;
  os.put('!');
  os.flush();
  printf("%s %d\n", o.str().c_str(), (int)(bool)os);
}
