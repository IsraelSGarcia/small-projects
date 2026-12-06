#include <string>
using namespace std;

typedef struct{} no;

typedef struct{} abp;

abp* criaArvore();

no* retornaRaiz(abp* arv);

no* criaNo(int chave);

void insereNo(abp* arv, no *novo);

int carregaNo(abp* arv, char* nomeArquivo);

string draw_tree(no* raiz);