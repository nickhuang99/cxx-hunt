struct T {
  template<int N> T(const char(&)[N]) {}
};
template<> T::T<5>(const char(&)[5]) {}   // explicit specialization of ctor template
T t({"awoo"});
