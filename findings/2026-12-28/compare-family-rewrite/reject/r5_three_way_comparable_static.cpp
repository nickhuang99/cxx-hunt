#include <compare>
#include <iostream>
struct NoCmp { int v; };
struct LtOnly { int v;
  bool operator==(const LtOnly&o)const{return v==o.v;}
  bool operator< (const LtOnly&o)const{return v< o.v;} };
struct WeakCmp { int v;
  bool operator==(const WeakCmp&o)const{return v==o.v;}
  std::weak_ordering operator<=>(const WeakCmp&o)const{return v<=>o.v;} };
struct BoolCmp { int v; bool operator<=>(const BoolCmp&o)const{return v==o.v;} };
struct SixWay { int v;
  bool operator==(const SixWay&o)const{return v==o.v;}
  bool operator!=(const SixWay&o)const{return v!=o.v;}
  bool operator< (const SixWay&o)const{return v< o.v;}
  bool operator> (const SixWay&o)const{return v> o.v;}
  bool operator<=(const SixWay&o)const{return v<=o.v;}
  bool operator>=(const SixWay&o)const{return v>=o.v;} };
int main(){
  std::cout << std::boolalpha
    << "three_way_comparable<NoCmp>            = " << std::three_way_comparable<NoCmp> << '\n'
    << "three_way_comparable<LtOnly>           = " << std::three_way_comparable<LtOnly> << '\n'
    << "three_way_comparable<WeakCmp,weak>     = " << std::three_way_comparable<WeakCmp,std::weak_ordering> << '\n'
    << "three_way_comparable<WeakCmp,strong>   = " << std::three_way_comparable<WeakCmp,std::strong_ordering> << '\n'
    << "three_way_comparable<WeakCmp,partial>  = " << std::three_way_comparable<WeakCmp,std::partial_ordering> << '\n'
    << "three_way_comparable<BoolCmp>          = " << std::three_way_comparable<BoolCmp> << '\n'
    << "three_way_comparable<SixWay>           = " << std::three_way_comparable<SixWay> << '\n';
}
