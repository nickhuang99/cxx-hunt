struct Test {
    static void func();
};

__declspec(naked) void Test::func() {
    __asm ret;
}

int main() {}
