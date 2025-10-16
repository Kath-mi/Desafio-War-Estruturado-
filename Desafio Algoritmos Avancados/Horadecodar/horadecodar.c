//Programa: Implementação de árvore binária em C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No{
  char valor[50];
  struct No* direita; //ponteiro para o filho direito
  struct No* esquerda; // ponteiro para o filho esquerdo
} No;

No* criarNo(const char* valor){
  No* novo = (No*)malloc(sizeof(No));
  if(novo == NULL){
    printf("Erro ao alocar memória\n");
    exit(1); // encerra o programa em caso de erro da memória
  }
  strcpy(novo->valor, valor); // copia a string valor para o campo do nó
  novo-> esquerda = NULL; // inicializa filho esquerdo como NULL
  novo-> direita = NULL; // inicializa filho direito como NULL
  return novo;
}

/*
  Função: inserir

  Insere um novo valor na árvore binária de forma recursiva.
  Usamos ordem alfabética p/organizar os nós
  - Se valor < nó atual -> vai para a subárvore esquerda
  - Se valor >= nó atual -> vai para a subárvore direita
*/
No* inserir(No* raiz, const char* valor){
  if(raiz==NULL){
    //Se a árvore (ou subárvore) está vazia, cria um novo nó
    return criarNo(valor);
  }
  //insere na subárvore esquerda
  if(strcmp(valor, raiz->valor) < 0){ //strcmp -> comparação de string
    raiz-> esquerda = inserir(raiz->esquerda,valor);
  } else{
    //insere na subárvore direita
    raiz -> direita = inserir(raiz->direita, valor);
  }
  return raiz;
}

/*
  Função : preOrdem 
  Percorre e imprime a árvore em pré-ordem (raiz, esquerda, direita)
*/
void preOrdem(No* raiz){
  if(raiz != NULL){
    printf("%s / ", raiz->valor); // visita o nó atual
    preOrdem(raiz->esquerda); // visita a subárvore esquerda
    preOrdem(raiz->direita); // visita a subárvore direita
  }
}

/*
  Função : emOrdem
  Percorre e imprime a árvore em ordem (esquerda, raiz, direita)
  ideal para exibir valores em ordem alfabética
*/
void emOrdem(No* raiz){
  if(raiz != NULL){
    emOrdem(raiz->esquerda); //esquerda primeiro
    printf("%s / ", raiz->valor); //depois a raiz
    emOrdem(raiz->direita); // depois a direita

  }
}


/*
  Função : pósOrdem
  Percorre e imprime a árvore em pós-ordem: (esquerda, direita, raiz)
  útil para liberar memória ou avaliar expressões
*/
void posOrdem(No* raiz){
  if(raiz !=NULL){
    posOrdem(raiz->esquerda); // esquerda
    posOrdem(raiz->direita); // direita
    printf("%s / ", raiz->valor); // raiz por ultimo

  }
}

/*
  Função : Liberar
  Libera recursivamente toda a memória alocada para a árvore
*/
void liberar(No* raiz){
  if(raiz != NULL){
    liberar(raiz->esquerda);
    liberar(raiz->direita);
    free(raiz); //libera o nó atual
  }
}

int main(){
  No* raiz = NULL;

  raiz = inserir(raiz, "Hall da entrada");
  raiz = inserir(raiz, "Sala de estar");
  raiz = inserir(raiz, "Biblioteca");
  raiz = inserir(raiz, "Quarto");

  printf("Pré-ordem: ");
  preOrdem(raiz);
  printf("\n");

  printf("Em ordem: ");
  emOrdem(raiz);
  printf("\n");

  printf("Pós-ordem: ");
  posOrdem(raiz);
  printf("\n");
  
  liberar(raiz);

  return 0;
}