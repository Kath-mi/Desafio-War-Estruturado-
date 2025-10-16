#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Estrutura de nó da BST
typedef struct  NoBST{
  char valor[50]; //array de caracteres tamanho 50
  struct NoBST * esquerda; // Aponta p/ nó filho à esquerda
  struct NoBST * direita; // Aponta p/ nó filho à direita
} NoBST;

// Cria um novo nó BST

NoBST* criarNoBST(const char* valor){
  NoBST* novo = (NoBST*)malloc(sizeof(NoBST)); //malloc retorna o endereço do nó criado, que será manipulado via ponteiro.
  strcpy(novo -> valor, valor); //copiar uma string, valor que foi passado 
  novo->esquerda = NULL; // ponteiro nulo indica 'não tem filho' (folha)
  novo->direita = NULL;// ponteiro nulo indica 'não tem filho'(folha)
  return novo;
}

//Insere elemento na BST (ordem alfabética)
NoBST* inserirBST(NoBST* raiz, const char* valor){
  if(raiz==NULL){
    return criarNoBST(valor);
  }
  if(strcmp(valor,raiz->valor) < 0){
    raiz->esquerda = inserirBST(raiz->esquerda,valor); // [PONTEIROS] liga o campo  "esquerda" para apontar para o novo subnó
  }
  else
    raiz->direita = inserirBST(raiz->direita,valor); // [PONTEIROS] liga o campo  "direita" para apontar para o novo subnó
    return raiz; // [PONTEIROS] sempre devolve o ponteiro (endereço) da raiz da árvore atualizada
}

// Busca na BST

bool buscarBST(NoBST* raiz,  const char* chave){
  if(raiz == NULL){
    return false;
  }
  if(strcmp(chave, raiz->valor)==0){
    return true;
  }
  if(strcmp(chave, raiz->valor) < 0){
    return buscarBST(raiz->esquerda, chave); // [PONTEIROS] vai seguindo o ponteiro para a esquerda
  }
  else
  return buscarBST(raiz->direita, chave); // [PONTEIROS] vai seguindo o ponteiro para a direita
}

// Percurso em ordem (ordem alfabética)
// visita a subárvore esquerda, o nó atula e depois a direita. Exibe valores em ordem alfabética (ou numérica).
void emOrdemBST(NoBST* raiz){
  if(raiz != NULL){
  emOrdemBST(raiz->esquerda); // [PONTEIROS] Percorre a subárvore à esquerda
  printf("%s ",raiz->valor );
  emOrdemBST(raiz->direita); // [PONTEIROS] Percorre a subárvore à direita
}
}

// Liberar memória da BST

void liberarBST(NoBST * raiz){
  if(raiz != NULL){
    liberarBST(raiz->esquerda); // [PONTEIROS] Libera toda a subárvore esquerda 
    liberarBST(raiz->direita); // [PONTEIROS] Libera toda a subárvore direita
    free(raiz); // [PONTEIROS] Libera nó atual; 
  }
}

// Trie : Árvore de Prefixos para strings

#define TAMANHO_ALFABETO 26
//estrutura do nó trie
typedef struct NoTrie{
  struct NoTrie* filhos[TAMANHO_ALFABETO];
  bool ehFimDePalavra;
}NoTrie;


//cria um novo nó trie
NoTrie* criarNoTrie(){
  NoTrie* novo = (NoTrie*)malloc(sizeof(NoTrie));
  novo -> ehFimDePalavra = false;
  for(int i = 0; i < TAMANHO_ALFABETO; i++){
    novo-> filhos[i] = NULL;
  }
}

//normaliza string (minúsculas, sem espaços/acentos)
void normalizar(const char* entrada, char* saida){
  int j = 0;
  for(int i = 0; entrada[i] != '\0'; i++){
    char c = entrada[i];
    if(c >= 'A' && c <= 'Z') c+=32; // converte maiúscula
    if(c >= 'a' && c <= 'z') saida[j++] = c; //apenas letras
  }
  saida[j] = '\0';
}
// insere palavra na Trie
void inserirTrie(NoTrie* raiz, const char* palavra){
  NoTrie* atual = raiz;
  for(int i = 0; palavra[i] != '\0'; i++){
    int indice = palavra[i] - 'a';
    if(atual->filhos[indice] == NULL) 
    atual->filhos[indice] = criarNoTrie();
    atual = atual -> filhos[indice];
  }
  atual -> ehFimDePalavra = true;
}
//Buscar palavra na Trie
bool buscarTrie(NoTrie* raiz, const char* palavra){
    NoTrie* atual = raiz; 
  for(int i=0; palavra[i] != '\0'; i++){
    int indice = palavra[i] - 'a';
    if(atual ->filhos[indice] == NULL)
    return false;
    atual = atual-> filhos[indice];
  }
  return atual != NULL && atual-> ehFimDePalavra;
}

// Lista palavras na Trie (lexicográfica)
void listarPalavras(NoTrie* no, char* buffer, int nivel){
  if(no-> ehFimDePalavra){
    buffer[nivel] = '\0';
    printf("%s ", buffer);
  }
  for(int i = 0; i< TAMANHO_ALFABETO; i++){
    if(no->filhos[i] != NULL){
      buffer[nivel] = 'a' + i;
      listarPalavras(no->filhos[i], buffer, nivel+1);
    }
  }
}

int main(){
  // BST
printf("\n==== BST ====\n");
NoBST* raizBST = NULL;
  raizBST = inserirBST(raizBST, "Pegadas de Lama");
  raizBST = inserirBST(raizBST, "Chave perdida");
  raizBST = inserirBST(raizBST, "Livro com pagina faltando");
  raizBST = inserirBST(raizBST, "Lencol manchado");
  raizBST = inserirBST(raizBST, "Gaveta perdida");

  printf("Em ordem (BST): ");
  emOrdemBST(raizBST);
  printf("\n Buscar 'Lencol manchado' (BST): %s \n", buscarBST(raizBST, "Lencol manchado")? "Encontrado": "Não encontrado");
  printf("Buscar 'Oculos' (BST): %s\n", buscarBST(raizBST, "Oculos") ? "Encontrado" : "Não Encontrado");

  // Trie
  printf("\n==== TRIE ====\n");
  NoTrie* raizTrie = criarNoTrie();
  char normalizada[100];

  // inserção de palavras normalizadas (minúsculo, sem espaço)
  normalizar("Pegadas de Lama", normalizada);
  inserirTrie(raizTrie, normalizada);
  normalizar("Chave perdida", normalizada);
  inserirTrie(raizTrie, normalizada);
  normalizar("Livro com pagina faltando", normalizada);
  inserirTrie(raizTrie, normalizada);
  normalizar("Lencol manchado", normalizada);
  inserirTrie(raizTrie,normalizada);
  normalizar("Gaveta perdida", normalizada);
  inserirTrie(raizTrie, normalizada);

  printf("Palavras na Trie");
  char buffer[100];

  listarPalavras(raizTrie, buffer, 0);
  printf("\n");
  normalizar("Lencol", normalizada);
  printf("Buscar 'lencolmanchado' (Trie): %s\n", buscarTrie(raizTrie, normalizada)? "Encontrado"  : "Não encontrado");
  normalizar("Oculos", normalizada);
  printf("Buscar 'oculos' (Trie):  %s \n", buscarTrie(raizTrie,normalizada) ? "Encontrado" : "Não encontrado");

  //liberação da memória
  free(raizBST);
  free(raizTrie);
  return 0;
}