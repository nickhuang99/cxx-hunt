struct f {
  int x;
  void f2 ()[[pre: [this]{return x;}()]] {}
};
