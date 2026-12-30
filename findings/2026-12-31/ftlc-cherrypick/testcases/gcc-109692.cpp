template <typename opt> concept always_true = true;

template <typename ...params>
struct variadic {
    template <typename opt> static void callee() { }
    static void bug() {
        ([]<bool x = always_true<params>>() { 
            if constexpr (x) callee<params>(); 
        }(), ...);
    }
};

int main() { variadic<int>::bug(); }
