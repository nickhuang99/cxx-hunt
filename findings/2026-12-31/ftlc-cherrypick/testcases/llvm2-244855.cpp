class C {
public:
    static constexpr int kAlign2 = 8;

private:
    static constexpr int kAlign3 = 8;

    static int s1;
    static int s2;
    static int s3;
};

__attribute__((aligned(8))) int C::s1 = 0;
__attribute__((aligned(C::kAlign2))) int C::s2 = 0;
__attribute__((aligned(C::kAlign3))) int C::s3 = 0;
