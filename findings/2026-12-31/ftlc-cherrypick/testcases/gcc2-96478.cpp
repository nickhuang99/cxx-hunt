template <class> int foo(){return 0;}
template <>
alignas (enum e{}) int foo<int>();