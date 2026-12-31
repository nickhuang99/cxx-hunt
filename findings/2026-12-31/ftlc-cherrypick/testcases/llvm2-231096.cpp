namespace repro {
    template<class T>
    struct Box {
        typedef T*(*vt)();
        vt fn_;
        template<class F> Box(F f) : fn_(f) {}
        T* operator ->() const { return fn_();   }
    };
struct HeaderType {
    int header_field = 144;
};

struct LocalType {
    int local_field = 7;
};
static HeaderType* makeHeader() { return new HeaderType; }
static auto g_header = Box<HeaderType>( [](){ return new HeaderType;});
}

namespace repro {
// static LocalType*  makeLocal()  { return new LocalType; }
static auto g_local = Box<LocalType>( [](){ return new LocalType;});
// static auto g_local = Box<LocalType>( makeLocal);
}

int main(){
    int lv = repro::g_local->local_field;
    int lv2 = repro::g_header->header_field;
    printf(" glocal = %d expect 7\n", lv);
    printf(" gheader = %d expect 144\n", lv2);
    return 0;
}
