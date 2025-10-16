#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura da sala com ponteiro para o pai
typedef struct Sala {
    char nome[50];
    char pista[100];
    struct Sala* direita;
    struct Sala* esquerda;
    struct Sala* pai;
} Sala;

// Função que cria uma sala dinamicamente
Sala* criarSala(const char* nome, const char* pista) {
    Sala* novo = (Sala*)malloc(sizeof(Sala));
    if (novo == NULL) {
        printf("Erro ao alocar memória\n");
        exit(1);
    }
    strcpy(novo->nome, nome);
    strcpy(novo->pista, pista);

    novo->esquerda = NULL;
    novo->direita = NULL;
    novo->pai = NULL;
    return novo;
}
//Estrutura da BST de pistas
typedef struct NoBST {
    char pista[100];
    struct NoBST *esquerda;
    struct NoBST *direita;
} NoBST;

// Função para criar nó da BST
NoBST* criarNoBST(const char* pista){
    NoBST* novo = (NoBST*)malloc(sizeof(NoBST));
    if(novo == NULL){
        printf("Erro ao alocar memória\n");
        exit(1);
    }
    strcpy(novo->pista, pista);
    novo-> esquerda = novo-> direita = NULL;
    return novo;
}
//Inserir na BST (ordenada por ordem alfabética, por exemplo)
NoBST* inserirBST(NoBST* raiz, const char* pista){
    if(raiz == NULL){
        return criarNoBST(pista);
    }
    if(strcmp(pista, raiz->pista) < 0)
    raiz -> esquerda = inserirBST(raiz->esquerda, pista);
    else if(strcmp(pista, raiz->pista) > 0 )
    raiz-> direita = inserirBST(raiz->direita, pista);
    return raiz;
}

// Função que permite explorar a mansão
void explorarSalas(Sala* s, NoBST** pistasColetadas) {
    int resOpt;

    while (1) {
        printf("\nVocê está na sala: %s\n", s->nome);

        if(strlen(s->pista)>0)
        printf("Pista encontrada: %s\n", s->pista);
        *pistasColetadas = inserirBST(*pistasColetadas, s->pista);
        // Mostra mensagem se não houver caminhos à frente
        if (s->esquerda == NULL && s->direita == NULL)
            printf("Não há mais caminhos à frente.\n");

        // Menu dinâmico
        if (s->esquerda != NULL)
            printf("1 - Ir para esquerda (%s)\n", s->esquerda->nome);
        if (s->direita != NULL)
            printf("2 - Ir para direita (%s)\n", s->direita->nome);
        if (s->pai != NULL)
            printf("3 - Voltar para a sala anterior (%s)\n", s->pai->nome);
        printf("0 - Sair\n");

        printf("Selecione o que quer fazer: ");
        scanf("%d", &resOpt);

        // Tratamento das escolhas
        switch (resOpt) {
            case 1:
                if (s->esquerda != NULL)
                    s = s->esquerda;
                else
                    printf("Opção inválida!\n");
                break;
            case 2:
                if (s->direita != NULL)
                    s = s->direita;
                else
                    printf("Opção inválida!\n");
                break;
            case 3:
                if (s->pai != NULL)
                    s = s->pai;
                else
                    printf("Não é possível voltar.\n");
                break;
            case 0:
                printf("Você saiu do jogo.\n");
                return;
            default:
                printf("Opção inválida! Tente novamente.\n");
        }
    }
}


//Mostrar pistas coletadas (in-ordem → fica ordenado)
void mostrarPistas(NoBST* raiz) {
    if (raiz != NULL) {
        mostrarPistas(raiz->esquerda);
        printf("- %s\n", raiz->pista);
        mostrarPistas(raiz->direita);
    }
}
int main() {

    NoBST* pistasColetadas = NULL;
    // Montando a árvore da mansão
    Sala* hall = criarSala("Hall de entrada", "Ha marcas de sapato no tapete.");
    
    hall->esquerda = criarSala("Biblioteca", "Um livro está fora do lugar...");
    hall->esquerda->pai = hall;

    hall->direita = criarSala("Sala de estar", "Um copo quebrado está no chão.");
    hall->direita->pai = hall;

    hall->direita->esquerda = criarSala("Cozinha", "A faca sumiu da gaveta.");
    hall->direita->esquerda->pai = hall->direita;

    // Inicia exploração
    explorarSalas(hall, &pistasColetadas);
    printf("\n=== Pistas coletadas ===\n");
    mostrarPistas(pistasColetadas);
    // Libera memória (opcional para programas pequenos)
    free(hall->direita->esquerda);
    free(hall->direita);
    free(hall->esquerda);
    free(hall);

    return 0;
}
