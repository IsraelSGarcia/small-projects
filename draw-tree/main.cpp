// time(clear && g++ -o main.exe main.cpp abp.cpp) && ./main.exe
#include <stdio.h>
#include "abp.h"
#include <iostream>
using namespace std;

int main(){
    abp* arv;
    char nomeArquivo[] = "entrada.txt";
    int retorno_carregaNo;

    arv = criaArvore();
    if(!arv){
        return -3;
    }
    
    retorno_carregaNo = carregaNo(arv, nomeArquivo);
    if(!retorno_carregaNo){
        return retorno_carregaNo;
    }

    cout << draw_tree(retornaRaiz(arv));

    return 0;
}