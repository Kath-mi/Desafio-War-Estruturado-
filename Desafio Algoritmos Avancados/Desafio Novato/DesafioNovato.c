#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura da sala com ponteiro para o pai
typedef struct Sala {
    char nome[50];
    struct Sala* direita;
    struct Sala* esquerda;
    struct Sala* pai;
} Sala;

// Função que cria uma sala dinamicamente
Sala* criarSala(const char* nome) {
    Sala* novo = (Sala*)malloc(sizeof(Sala));
    if (novo == NULL) {
        printf("Erro ao alocar memória\n");
        exit(1);
    }
    strcpy(novo->nome, nome);
    novo->esquerda = NULL;
    novo->direita = NULL;
    novo->pai = NULL;
    return novo;
}

// Função que permite explorar a mansão
void explorarSalas(Sala* s) {
    int resOpt;

    while (1) {
        printf("\nVocê está na sala: %s\n", s->nome);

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

int main() {
    // Montando a árvore da mansão
    Sala* hall = criarSala("Hall de entrada");
    
    hall->esquerda = criarSala("Biblioteca");
    hall->esquerda->pai = hall;

    hall->direita = criarSala("Sala de estar");
    hall->direita->pai = hall;

    hall->direita->esquerda = criarSala("Cozinha");
    hall->direita->esquerda->pai = hall->direita;

    // Inicia exploração
    explorarSalas(hall);

    // Libera memória (opcional para programas pequenos)
    free(hall->direita->esquerda);
    free(hall->direita);
    free(hall->esquerda);
    free(hall);

    return 0;
}
