struct T {
  template<int N> void f(const char(&)[N]) {}
};
template<> void T::f<5>(const char(&)[5]) {}   // explicit spec of member function template AFTER class
int main() { T t; t.f("awoo"); }
