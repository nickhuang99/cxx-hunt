constexpr auto f = [](auto& x){
    x.m();
};

class A{
    friend decltype(f);
    void m() {}
public:
    void n() {
        f(*this);
    }
};

int main(){
    A{}.n();
}
