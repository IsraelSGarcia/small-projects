// gcc -o exercise-1 exercise-1.c && ./exercise-1 < exercise-1.in
#include <stdio.h>

int factorial(int n){
    if(n <= 1) return 1;
    return n * factorial(n - 1);
}

int main(){
    int n;
    while(scanf("%d", &n) == 1 && n >= 0){
        printf("%d\n", factorial(n));
    }
    return 0;
}