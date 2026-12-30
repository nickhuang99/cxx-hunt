for(unsigned u=0;u<5;++u){
    static bool b={};
    static int i={};
    printf("%i %i %i %i\n",--(static bool){},--b,--(static int){},--i);
}