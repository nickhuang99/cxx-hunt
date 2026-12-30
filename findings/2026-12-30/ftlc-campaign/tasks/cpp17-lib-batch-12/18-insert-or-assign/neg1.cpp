// mapped assignability is required: a const mapped type cannot be assigned => ill-formed
#include <map>
int main(){ std::map<int, const int> m; m.insert_or_assign(1, 2); return 0; }
