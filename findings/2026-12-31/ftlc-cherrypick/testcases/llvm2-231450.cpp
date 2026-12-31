template<auto& V>
void func_ref() {
    __asm call V;
}

template<auto V>
void func_val() {
    __asm call V;
}

void func2() {}

int main() {
    // func_val<0>(); // compiles with <source>:3:16: error: cannot compile this l-value expression yet
    func_ref<func2>(); // works
    func_val<&func2>(); // crashes/freezes the compiler
}
