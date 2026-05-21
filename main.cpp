#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_MAX_PALAVRA 16 // 15 letras + '\0'

typedef struct NoArvore {
    char palavra[TAM_MAX_PALAVRA];
    int contagem;
    struct NoArvore *esq, *dir;
} NoArvore;

// Função para criar um novo nó da árvore
NoArvore* novoNo(const char *palavra) {
    NoArvore* no = (NoArvore*) malloc(sizeof(NoArvore));
    strcpy(no->palavra, palavra);
    no->contagem = 1;
    no->esq = no->dir = NULL;
    return no;
}

// Função para inserir uma palavra na árvore
NoArvore* inserir(NoArvore* raiz, const char *palavra) {
    if (raiz == NULL) {
        return novoNo(palavra);
    }

    int cmp = strcmp(palavra, raiz->palavra);

    if (cmp == 0) {
        raiz->contagem++;
    } else if (cmp < 0) {
        raiz->esq = inserir(raiz->esq, palavra);
    } else {
        raiz->dir = inserir(raiz->dir, palavra);
    }

    return raiz;
}

// Percorre a árvore em ordem alfabética e imprime os dados
void emOrdem(NoArvore* raiz) {
    if (raiz != NULL) {
        emOrdem(raiz->esq);
        printf("%s (%d)\n", raiz->palavra, raiz->contagem);
        emOrdem(raiz->dir);
    }
}

// Libera memória da árvore
void liberarArvore(NoArvore* raiz) {
    if (raiz != NULL) {
        liberarArvore(raiz->esq);
        liberarArvore(raiz->dir);
        free(raiz);
    }
}

void processaPalavras(char *str[]) {
    NoArvore* raiz = NULL;

    for (int i = 0; str[i][0] != '\0'; i++) {
        raiz = inserir(raiz, str[i]);
    }

    emOrdem(raiz);
    liberarArvore(raiz);
}

int main() {
    char *palavras[] = {
        "carro", "navio", "carro", "aviao", "carro",
        "camelo", "carro", "motocicleta", "carro",
        "navio", "aviao", "carro", "navio", "", // "" marca o fim
    };

    processaPalavras(palavras);

    return 0;
}