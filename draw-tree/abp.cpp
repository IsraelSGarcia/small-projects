#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <vector>
#include <iostream>
using namespace std;

typedef struct no{
    int chave;
    struct no* esq;
    struct no* dir;
} no;

typedef struct abp{
    no* raiz;
} abp;

abp* criaArvore(){
    abp* a = (abp*)malloc(sizeof(abp));
    if(!a){
        return NULL;
    }
    a->raiz = NULL;
    return a;
}

no* retornaRaiz(abp* arv){
    return arv->raiz;
}

no* criaNo(int chave){
    no* n = (no*)malloc(sizeof(no));
    if(!n){
        return NULL;
    }
    n->chave = chave;
    n->esq = NULL;
    n->dir = NULL;
    return n;
}

void insereNo(abp* arv, no *novo){
    no *aux, *pai;
    if(!arv->raiz){
        arv->raiz = novo;
        return;
    }
    aux = arv->raiz;
    while(aux){
        pai = aux;
        if(novo->chave < aux->chave){
            aux = aux->esq;
        }
        else{
            aux = aux->dir;
        }
    }
    if(novo->chave < pai->chave){
        pai->esq = novo;
    }
    else{
        pai->dir = novo;
    }
}

int carregaNo(abp* arv, char* nomeArquivo){
    int chave;
    no* novo;

    FILE* arq = fopen(nomeArquivo, "r");
    if(!arq){
        return -1;
    }
    while(!feof(arq)){
        if(fscanf(arq, "%d", &chave) != 1){
            break;
        }
        novo = criaNo(chave);
        if(!novo){
            return -2;
        }
        insereNo(arv, novo);
    }
    fclose(arq);
    return 1;
}

struct pos_info {
    size_t depth;
    size_t start;
    size_t end;
    size_t father_start;
    size_t father_end;
    pos_info(size_t d, size_t s, size_t e, size_t fs, size_t fe) : depth(d), start(s), end(e), father_start(fs), father_end(fe) {}
};

pair<size_t, size_t> draw_tree_rec(no* raiz, vector<string>& number_lines, const size_t depth, size_t& available_pos, vector<pos_info>& relationships){
    if(!raiz){
        return {ULLONG_MAX, ULLONG_MAX};
    }
    pair<size_t, size_t> esq = draw_tree_rec(raiz->esq, number_lines, depth + 1, available_pos, relationships);
    if(number_lines.size() <= depth){
        number_lines.resize(depth + 1);
    }
    while(number_lines[depth].size() < available_pos){
        number_lines[depth] += ' ';
    }
    const size_t start_pos = number_lines[depth].size();
    number_lines[depth] += to_string(raiz->chave);
    available_pos = number_lines[depth].size() + 1;
    pair<size_t, size_t> dir = draw_tree_rec(raiz->dir, number_lines, depth + 1, available_pos, relationships);

    if(esq.first != ULLONG_MAX){
        relationships.push_back(pos_info(depth+1, esq.first, esq.second, start_pos, number_lines[depth].size()-1));
    }
    if(dir.first != ULLONG_MAX){
        relationships.push_back(pos_info(depth+1, dir.first, dir.second, start_pos, number_lines[depth].size()-1));
    }
    return {start_pos, number_lines[depth].size()-1};
}

string draw_tree(no* raiz){
    vector<string> number_lines;
    size_t available_pos = 0;
    vector<pos_info> relationships;
    draw_tree_rec(raiz, number_lines, 0, available_pos, relationships);

    vector<string> edge_lines(number_lines.size()-1);
    for(size_t i = 0; i < relationships.size(); ++i){
        if(relationships[i].end < relationships[i].father_start){
            while(edge_lines[relationships[i].depth-1].size() < relationships[i].end+1){
                edge_lines[relationships[i].depth-1] += ' ';
            }
            edge_lines[relationships[i].depth-1] += '/';
            for(size_t j = relationships[i].end+2; j < relationships[i].father_start; ++j){
                number_lines[relationships[i].depth-1][j] = '_';
            }
        }
        else{
            while(edge_lines[relationships[i].depth-1].size() < relationships[i].start-1){
                edge_lines[relationships[i].depth-1] += ' ';
            }
            edge_lines[relationships[i].depth-1] += '\\';
            for(size_t j = relationships[i].father_end+1; j < relationships[i].start-1; ++j){
                if(number_lines[relationships[i].depth-1].size()-1 < j){
                    number_lines[relationships[i].depth-1] += '_';
                }
                else{
                    number_lines[relationships[i].depth-1][j] = '_';
                }
            }
        }
    }
    string drawing;
    for(size_t i = 0; i < number_lines.size(); ++i){
        drawing += number_lines[i] + '\n';
        if(i <= number_lines.size() -2)
        drawing += edge_lines[i] + '\n';
    }
    return drawing;
}