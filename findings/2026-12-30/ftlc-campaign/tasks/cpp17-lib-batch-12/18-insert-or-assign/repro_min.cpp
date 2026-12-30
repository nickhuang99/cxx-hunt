// insert_or_assign on a map whose mapped_type is const int:
// mapped must be CopyAssignable/assignable ([map.cons] / [associative.reqmts]);
// assigning to a const member subobject is ill-formed -> gcc/clang reject, ftlc accepts.
#include <map>
int main(){ std::map<int, const int> m{{1,1}}; m.insert_or_assign(1, 5); return (int)m.size(); }
