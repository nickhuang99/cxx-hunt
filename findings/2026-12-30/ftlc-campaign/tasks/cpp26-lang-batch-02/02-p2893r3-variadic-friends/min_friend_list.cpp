// C++26 friend-type-specifier-list: friend class A, B; -- both A and B must be friends
// (ISO [dcl.friend] since C++26 replaces the until-C++26 elaborated-type-specifier form)
class B {};
struct Y { friend class A, B; private: int x = 7; };
class A { public: int peek(Y& y) const { return y.x; } };
int main() { Y y; A a; return a.peek(y); }
