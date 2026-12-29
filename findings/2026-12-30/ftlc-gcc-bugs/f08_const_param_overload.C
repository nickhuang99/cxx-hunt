template<class T> struct Probe {
  static int f(const T){ return 1; }
  static int f(T){ return 2; }
};
int main(){}
