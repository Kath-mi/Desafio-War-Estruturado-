#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANHO_TABELA 10 // tamanho fixo da tabela hash

// Nó da lista ligada usada para encadeamento
typedef struct Nodo{
  char valor[50];
  struct Nodo* proximo;
} Nodo;

// tabela hash: vetor de ponteiros para o início da lista
Nodo* tabela_chaining[TAMANHO_TABELA];

// função hash simples : soma dos valores ASCII e módulo pelo tamanho da tabela
int funcao_hash(const char* chave){
  int soma = 0;
  for(int i = 0 ; chave[i] != '\0'; i++)
    soma += chave[i];
  return soma % TAMANHO_TABELA;
}

// inserção com encadeamento
void inserir_chaining(const char* valor){
  int indice = funcao_hash(valor);
  Nodo* novo = (Nodo*)malloc(sizeof(Nodo));
  strcpy(novo->valor, valor);
  novo->proximo = tabela_chaining[indice]; // Insere no início da lista
  tabela_chaining[indice] = novo;
}

// busca com encadeamento
Nodo* buscar_chaining(const char* valor){
  int indice = funcao_hash(valor);
  Nodo* atual = tabela_chaining[indice];
  while(atual != NULL){
    if(strcmp(atual->valor, valor) == 0)
      return atual; // encontrado
    atual = atual->proximo;
  }
  return NULL; // não encontrado
}

// remoção com encadeamento
void remover_chaining(const char* valor){
  int indice = funcao_hash(valor);
  Nodo* atual = tabela_chaining[indice];
  Nodo* anterior = NULL;
  while (atual != NULL){
    if (strcmp(atual->valor, valor) == 0){
      if (anterior == NULL)
        tabela_chaining[indice] = atual->proximo; 
      else
        anterior->proximo = atual->proximo;
      free(atual);
      printf("'%s' removido (chaining).\n", valor);
      return;
    }
    anterior = atual;
    atual = atual->proximo;
  }
  printf("'%s' não encontrado para remoção (chaining).\n", valor);  
}

// visualização da tabela com encadeamento
void mostrar_chaining(){
  printf("\nTabela hash (Chaining): \n");
  for (int i = 0; i < TAMANHO_TABELA; i++){ 
    printf("[%d]: ", i);
    Nodo* atual = tabela_chaining[i];
    while (atual != NULL){
      printf("%s -> ", atual->valor);
      atual = atual->proximo;
    }
    printf("NULL\n");
  }
}

// Estrutura de entrada para sondagem linear
typedef struct{
    char valor[50];
    int ocupado; // 0 = livre, 1 = ocupado, -1 = removido
} Entrada;

Entrada tabela_linear[TAMANHO_TABELA]; // declaração da tabela linear

// inserção com sondagem linear
void inserir_linear(const char* valor){
  int indice = funcao_hash(valor);
  for (int i = 0; i < TAMANHO_TABELA; i++){
    int pos = (indice + i) % TAMANHO_TABELA;  // percorre circularmente
    if (tabela_linear[pos].ocupado == 0 || tabela_linear[pos].ocupado == -1){
      strcpy(tabela_linear[pos].valor, valor);
      tabela_linear[pos].ocupado = 1;
      return;
    }
  }
  printf("Tabela cheia. Não foi possivel inserir '%s'.\n", valor);
}

// busca com sondagem linear
int buscar_linear(const char* valor){
  int indice = funcao_hash(valor);
  for (int i = 0; i < TAMANHO_TABELA; i++){
    int pos = (indice + i) % TAMANHO_TABELA;
    if (tabela_linear[pos].ocupado == 0)
      return -1; // não está presente
    if (tabela_linear[pos].ocupado == 1 && strcmp(tabela_linear[pos].valor, valor) == 0)
      return pos;
  }
  return -1; // não encontrado
}

// remoção com sondagem linear
void remover_linear(const char* valor){
  int pos = buscar_linear(valor);
  if(pos == -1){
    printf("'%s' não encontrado para remoção (linear).\n", valor);
    return;
  }
  tabela_linear[pos].ocupado = -1; // marca como removido
  printf("'%s' removido (linear).\n", valor);
}

// visualização da tabela com sondagem linear
void mostrar_linear(){
  printf("\nTabela Hash (Linear Probing): \n");
  for (int i = 0; i < TAMANHO_TABELA; i++){
    printf("[%d]: ", i);
    if (tabela_linear[i].ocupado == 1)
      printf("%s\n", tabela_linear[i].valor);
    else if (tabela_linear[i].ocupado == -1)
      printf("<removido>\n");
    else
      printf("<livre>\n");
  }
}

int main(){
  // inicializa as tabelas
  for(int i = 0; i < TAMANHO_TABELA; i++){
    tabela_chaining[i] = NULL;
    tabela_linear[i].ocupado = 0;
  } 

  // palavras de exemplo
  const char* palavras[] = {
    "Ana", "Bruno", "Carlos", "Amanda", "Paulo",
    "Lucas", "Marina", "Joana", "Roberta", "Clara", "Daniel"
  };
  int n = sizeof(palavras) / sizeof(palavras[0]);

  // inserção nas duas tabelas
  for(int i = 0; i < n; i++){
    inserir_chaining(palavras[i]);
    inserir_linear(palavras[i]);
  }

  // visualização das tabelas após a inserção
  mostrar_chaining();
  mostrar_linear(); 

  // buscar por alguns nomes
  printf("\nBuscando 'Bruno' (chaining): %s\n", 
        buscar_chaining("Bruno") ? "Encontrado" : "Não encontrado");

  printf("Buscando 'Joana' (linear): %s\n", 
        buscar_linear("Joana") != -1 ? "Encontrado" : "Não encontrado");

  printf("Buscando 'Zeca' (chaining): %s\n", 
        buscar_chaining("Zeca") ? "Encontrado" : "Não encontrado");

  // remoção de alguns nomes
  remover_chaining("Carlos");
  remover_linear("Carlos");
  remover_chaining("Zeca"); // teste de não existente
  remover_linear("Zeca");   // teste de não existente

  // visualização final das tabelas
  mostrar_chaining();
  mostrar_linear();

  // liberação da memória da tabela chaining
  for(int i = 0; i < TAMANHO_TABELA; i++){
    Nodo* atual = tabela_chaining[i];
    while(atual != NULL){
      Nodo* temp = atual;
      atual = atual->proximo;
      free(temp);
    }
  }
  return 0;
}
