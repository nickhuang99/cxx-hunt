// 关键：把 const L 作为函数参数类型时，gcc 报出的是什么？
// 用重载区分 const 与非 const 指针
template<class T> struct Show;

template<class T> struct Probe {
  static int f(const T){ return 1; }      // const 版本
  static int f(T){ return 2; }            // 非 const 版本 —— 若不歧义则说明 const 被丢
};
int main(){ return 0; }
