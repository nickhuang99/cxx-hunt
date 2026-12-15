// P2843R3 Diagnosing Preprocessor Errors: 不可达的 #elif 里写语法错也要诊断
#if 0
#elif 1/0
#endif
int main(){ return 0; }
