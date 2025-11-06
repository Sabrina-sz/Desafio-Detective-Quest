#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Define a estrutura de um cômodo (nó) da mansão.
 * * Cada sala possui um nome e ponteiros para as salas
 * à esquerda e à direita.
 */
typedef struct Sala {
    char nome[100];
    struct Sala* esquerda;
    struct Sala* direita;
} Sala;

// --- Protótipos das Funções ---
Sala* criarSala(const char* nome);
void explorarSalas(Sala* salaAtual);
void liberarMemoria(Sala* sala);

/**
 * @brief Aloca dinamicamente e inicializa uma nova Sala.
 * * @param nome O nome a ser atribuído à sala.
 * @return Um ponteiro para a nova Sala criada.
 */
Sala* criarSala(const char* nome) {
    // 1. Aloca memória para a estrutura da Sala
    Sala* novaSala = (Sala*)malloc(sizeof(Sala));
    
    // 2. Verifica se a alocação foi bem-sucedida
    if (novaSala == NULL) {
        printf("Erro fatal: Falha ao alocar memória para a sala!\n");
        exit(1); // Encerra o programa se não houver memória
    }
    
    // 3. Inicializa os valores da sala
    strcpy(novaSala->nome, nome);
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    
    // 4. Retorna o ponteiro para a sala criada
    return novaSala;
}

/**
 * @brief Inicia a navegação interativa do jogador pela mansão.
 * * A exploração começa na sala fornecida (raiz) e continua
 * até que o jogador chegue a um nó-folha (sem saídas).
 * * @param salaAtual A sala inicial da exploração (normalmente o Hall).
 */
void explorarSalas(Sala* salaAtual) {
    char escolha;

    // O loop continua enquanto estivermos em uma sala válida
    while (salaAtual != NULL) {
        printf("\n----------------------------------------\n");
        printf("Você está em: %s\n", salaAtual->nome);

        // Verifica se é um nó-folha (fim do caminho)
        if (salaAtual->esquerda == NULL && salaAtual->direita == NULL) {
            printf("Você chegou a um fim de caminho. Não há mais para onde ir.\n");
            break; // Sai do loop de exploração
        }

        // Apresenta as opções de caminho
        printf("Escolha seu caminho:\n");
        if (salaAtual->esquerda != NULL) {
            printf(" (e) Esquerda: %s\n", salaAtual->esquerda->nome);
        }
        if (salaAtual->direita != NULL) {
            printf(" (d) Direita: %s\n", salaAtual->direita->nome);
        }
        printf("Sua escolha: ");

        // Lê a escolha do jogador (com um espaço antes de %c para ignorar 'enters' anteriores)
        scanf(" %c", &escolha);

        // Processa a escolha
        if (escolha == 'e' || escolha == 'E') {
            if (salaAtual->esquerda != NULL) {
                salaAtual = salaAtual->esquerda; // Move para a esquerda
            } else {
                printf("Caminho bloqueado. Tente novamente.\n");
            }
        } else if (escolha == 'd' || escolha == 'D') {
            if (salaAtual->direita != NULL) {
                salaAtual = salaAtual->direita; // Move para a direita
            } else {
                printf("Caminho bloqueado. Tente novamente.\n");
            }
        } else {
            printf("Opção inválida. Por favor, escolha 'e' ou 'd'.\n");
        }
    }
}

/**
 * @brief Libera toda a memória alocada para a árvore (mansão).
 * * Utiliza um percurso em pós-ordem para garantir que os nós
 * filhos sejam liberados antes dos nós pais.
 * * @param sala O nó raiz da árvore a ser liberada.
 */
void liberarMemoria(Sala* sala) {
    if (sala == NULL) {
        return;
    }
    
    // 1. Libera os filhos primeiro
    liberarMemoria(sala->esquerda);
    liberarMemoria(sala->direita);
    
    // 2. Libera o nó atual
    // printf("Debug: Liberando %s\n", sala->nome); // (Opcional: para depuração)
    free(sala);
}

/**
 * @brief Função principal do programa Detective Quest.
 * * Monta o mapa inicial da mansão (a árvore binária) e
 * dá início à exploração do jogador.
 */
int main() {
    // --- Montagem do Mapa da Mansão ---
    // A árvore é criada de forma manual no código, conforme os requisitos.
    
    // Nível 0 (Raiz)
    Sala* hall = criarSala("Hall de Entrada");

    // Nível 1
    hall->esquerda = criarSala("Sala de Estar");
    hall->direita = criarSala("Sala de Jantar");

    // Nível 2
    hall->esquerda->esquerda = criarSala("Biblioteca");
    hall->esquerda->direita = criarSala("Jardim de Inverno");
    hall->direita->direita = criarSala("Cozinha"); // A Sala de Jantar não tem caminho à esquerda

    // Nível 3 (Folhas)
    hall->esquerda->esquerda->esquerda = criarSala("Escritório Secreto"); // Fim de caminho
    hall->direita->direita->esquerda = criarSala("Despensa"); // Fim de caminho
    
    // --- Início da Exploração ---
    printf("--- Bem-vindo ao Detective Quest ---\n");
    printf("Explore a mansão e descubra os segredos.\n");
    printf("Você começa no Hall de Entrada.\n");

    explorarSalas(hall);

    // --- Limpeza ---
    // Libera toda a memória alocada dinamicamente ao final do programa
    liberarMemoria(hall);
    
    printf("\nObrigado por jogar!\n");

    return 0;
}