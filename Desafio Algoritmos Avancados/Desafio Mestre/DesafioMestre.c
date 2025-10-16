#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM 10  // tamanho da tabela hash

// ===================== Estrutura das salas =====================
typedef struct Sala {
    char nome[50];           // nome da sala
    char pista[100];         // pista associada à sala
    struct Sala* direita;    // ponteiro para sala à direita
    struct Sala* esquerda;   // ponteiro para sala à esquerda
    struct Sala* pai;        // ponteiro para sala anterior
} Sala;

// Função que cria dinamicamente uma sala
Sala* criarSala(const char* nome, const char* pista) {
    Sala* novo = (Sala*)malloc(sizeof(Sala));
    if (!novo) {
        printf("Erro ao alocar memória\n");
        exit(1);
    }
    strcpy(novo->nome, nome);
    strcpy(novo->pista, pista);
    novo->esquerda = novo->direita = novo->pai = NULL;
    return novo;
}

// ===================== BST de pistas =====================
typedef struct NoBST {
    char pista[100];         // pista armazenada no nó
    struct NoBST* esquerda;  // ponteiro para nó esquerdo
    struct NoBST* direita;   // ponteiro para nó direito
} NoBST;

// Cria um nó da BST
NoBST* criarNoBST(const char* pista){
    NoBST* novo = (NoBST*)malloc(sizeof(NoBST));
    strcpy(novo->pista, pista);
    novo->esquerda = novo->direita = NULL;
    return novo;
}

// Insere pista na BST de forma ordenada, sem duplicatas
NoBST* inserirPistaBST(NoBST* raiz, const char* pista){
    if (!raiz) return criarNoBST(pista);
    int cmp = strcmp(pista, raiz->pista);
    if (cmp < 0) raiz->esquerda = inserirPistaBST(raiz->esquerda, pista);
    else if (cmp > 0) raiz->direita = inserirPistaBST(raiz->direita, pista);
    return raiz;
}

// Mostra todas as pistas coletadas em ordem alfabética
void mostrarPistas(NoBST* raiz) {
    if (!raiz) return;
    mostrarPistas(raiz->esquerda);
    printf("- %s\n", raiz->pista);
    mostrarPistas(raiz->direita);
}

// Libera memória da BST
void liberarBST(NoBST* raiz){
    if (!raiz) return;
    liberarBST(raiz->esquerda);
    liberarBST(raiz->direita);
    free(raiz);
}

// ===================== Tabela Hash =====================
typedef struct NoHash{
    char pista[100];        // chave
    char suspeito[50];      // valor
    struct NoHash* proximo; // ponteiro para próximo nó (em caso de colisão)
} NoHash;

typedef struct {
    NoHash* tabela[TAM];    // vetor de ponteiros para listas encadeadas
} HashTable;

// Função hash simples (soma dos caracteres módulo TAM)
int funcao_hash(const char* str){
    int soma = 0;
    for (int i = 0; str[i]; i++)
        soma += str[i];
    return soma % TAM;
}

// Cria tabela hash
HashTable* criarHash() {
    HashTable* h = (HashTable*)malloc(sizeof(HashTable));
    for (int i = 0; i < TAM; i++) h->tabela[i] = NULL;
    return h;
}

// Insere pista e suspeito na hash
void inserirNaHash(HashTable* h, const char* pista, const char* suspeito){
    int ind = funcao_hash(pista);
    NoHash* novo = (NoHash*)malloc(sizeof(NoHash));
    strcpy(novo->pista, pista);
    strcpy(novo->suspeito, suspeito);
    novo->proximo = h->tabela[ind];
    h->tabela[ind] = novo;
}

// Busca suspeito associado a uma pista
char* encontrarSuspeito(HashTable* h, const char* pista){
    int ind = funcao_hash(pista);
    NoHash* atual = h->tabela[ind];
    while (atual){
        if (strcmp(atual->pista, pista) == 0)
            return atual->suspeito;
        atual = atual->proximo;
    }
    return NULL;
}

// Libera memória da tabela hash
void liberarHash(HashTable* h){
    for (int i = 0; i < TAM; i++){
        NoHash* atual = h->tabela[i];
        while (atual){
            NoHash* temp = atual;
            atual = atual->proximo;
            free(temp);
        }
    }
    free(h);
}

// ===================== Exploração interativa =====================
void explorarSalas(Sala* s, NoBST** pistasColetadas){
    char op;
    while(1){
        printf("\nVocê está na sala: %s\n", s->nome);
        if(strlen(s->pista) > 0){
            printf("Pista encontrada: %s\n", s->pista);
            *pistasColetadas = inserirPistaBST(*pistasColetadas, s->pista);
        }

        printf("\nEscolha: (e) esquerda, (d) direita, (v) voltar, (s) sair: ");
        scanf(" %c", &op);
        if(op=='e'){
            if(s->esquerda) s = s->esquerda;
            else printf("Não há sala à esquerda!\n");
        } else if(op=='d'){
            if(s->direita) s = s->direita;
            else printf("Não há sala à direita!\n");
        } else if(op=='v'){
            if(s->pai) s = s->pai;
            else printf("Não é possível voltar!\n");
        } else if(op=='s') break;
        else printf("Opção inválida!\n");
    }
}

// ===================== Verificação de suspeito =====================
int verificarSuspeitoFinal(NoBST* raiz, HashTable* h, const char* suspeito){
    if(!raiz) return 0;
    int count = verificarSuspeitoFinal(raiz->esquerda, h, suspeito);
    char* s = encontrarSuspeito(h, raiz->pista);
    if(s && strcmp(s, suspeito) == 0) count++;
    count += verificarSuspeitoFinal(raiz->direita, h, suspeito);
    return count;
}

// ===================== MAIN =====================
int main(){
    // Montagem da mansão
    Sala* hall = criarSala("Hall de entrada","Ha marcas de sapato no tapete.");
    hall->esquerda = criarSala("Biblioteca","Um livro está fora do lugar...");
    hall->esquerda->pai = hall;
    hall->direita = criarSala("Sala de estar","Um copo quebrado está no chão.");
    hall->direita->pai = hall;
    hall->direita->esquerda = criarSala("Cozinha","A faca sumiu da gaveta.");
    hall->direita->esquerda->pai = hall->direita;

    // BST de pistas e tabela hash
    NoBST* pistasColetadas = NULL;
    HashTable* tabela = criarHash();

    // Inserção de pistas e suspeitos na hash
    inserirNaHash(tabela,"Ha marcas de sapato no tapete.","Suspeito1");
    inserirNaHash(tabela,"Um livro está fora do lugar...","Suspeito2");
    inserirNaHash(tabela,"Um copo quebrado está no chão.","Suspeito1");
    inserirNaHash(tabela,"A faca sumiu da gaveta.","Suspeito3");

    // Exploração interativa
    explorarSalas(hall, &pistasColetadas);

    // Mostrar pistas coletadas
    printf("\n=== Pistas coletadas ===\n");
    mostrarPistas(pistasColetadas);

    // Acusação final
    char suspeito[50];
    printf("\nAcuse um suspeito: ");
    scanf(" %[^\n]s", suspeito);

    int cont = verificarSuspeitoFinal(pistasColetadas, tabela, suspeito);
    if(cont >= 2)
        printf("Acusação correta! %d pistas apontam para %s.\n", cont, suspeito);
    else
        printf("Acusação incorreta! Apenas %d pista(s) apontam para %s.\n", cont, suspeito);

    // Liberação de memória
    liberarBST(pistasColetadas);
    liberarHash(tabela);
    free(hall->direita->esquerda);
    free(hall->direita);
    free(hall->esquerda);
    free(hall);

    return 0;
}
