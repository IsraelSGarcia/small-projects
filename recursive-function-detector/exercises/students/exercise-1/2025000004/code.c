#include <stdio.h>
/*

int factorial(){
    return factorial();
}

*/

int factorial(int n){
    int result = 1;
    if(n == 0){
        return 1;
    }
    for(int i = 2; i <= n; ++i){
        result *= i;
    }
    return result;
}

int main(){
    int n;
    while(scanf("%d", &n) == 1 && n >= 0){
        printf("%d\n", factorial(n));
    }
    return 0;
}
