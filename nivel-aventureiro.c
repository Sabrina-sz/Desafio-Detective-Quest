#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Estrutura da Árvore da Mansão (Mapa) ---
/**
 * @brief Define a estrutura de um cômodo (nó) da mansão.
 * Cada sala possui um nome, uma pista opcional (string),
 * e ponteiros para as salas à esquerda e à direita.
 */
typedef struct Sala {
    char nome[100];
    char pista[100]; // Armazena a pista. Vazio ("") se não houver.
    struct Sala* esquerda;
    struct Sala* direita;
} Sala;

// --- Estrutura da Árvore de Pistas (BST) ---
/**
 * @brief Define a estrutura de um nó da Árvore de Pistas (BST).
 * Cada nó armazena uma pista (string) e mantém a ordem alfabética.
 */
typedef struct PistaNode {
    char pista[100];
    struct PistaNode* esquerda;
    struct PistaNode* direita;
} PistaNode;

// --- Protótipos das Funções ---
Sala* criarSala(const char* nome, const char* pista);
PistaNode* criarPistaNode(const char* pista);
void inserirPista(PistaNode** raizPistas, const char* pista);
void explorarSalasComPistas(Sala* salaAtual, PistaNode** raizPistas);
void exibirPistas(PistaNode* raizPistas);
void liberarMemoriaSala(Sala* sala);
void liberarMemoriaPista(PistaNode* no);

/**
 * @brief Aloca dinamicamente e inicializa uma nova Sala (cômodo).
 * @param nome O nome a ser atribuído à sala.
 * @param pista A pista encontrada na sala (pode ser NULL ou "").
 * @return Um ponteiro para a nova Sala criada.
 */
Sala* criarSala(const char* nome, const char* pista) {
    // 1. Aloca memória
    Sala* novaSala = (Sala*)malloc(sizeof(Sala));
    if (novaSala == NULL) {
        printf("Erro fatal: Falha ao alocar memória para a sala!\n");
        exit(1);
    }
    
    // 2. Define o nome
    strcpy(novaSala->nome, nome);
    
    // 3. Define a pista (se houver)
    if (pista != NULL && strlen(pista) > 0) {
        strcpy(novaSala->pista, pista);
    } else {
        strcpy(novaSala->pista, ""); // Garante que o campo está vazio se não houver pista
    }
    
    // 4. Inicializa os filhos
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    
    return novaSala;
}

/**
 * @brief (Função auxiliar) Cria um novo nó para a BST de Pistas.
 * @param pista O texto da pista a ser armazenado.
 * @return Um ponteiro para o novo PistaNode.
 */
PistaNode* criarPistaNode(const char* pista) {
    PistaNode* novoNode = (PistaNode*)malloc(sizeof(PistaNode));
    if (novoNode == NULL) {
        printf("Erro fatal: Falha ao alocar memória para a pista!\n");
        exit(1);
    }
    strcpy(novoNode->pista, pista);
    novoNode->esquerda = NULL;
    novoNode->direita = NULL;
    return novoNode;
}

/**
 * @brief Insere uma nova pista na Árvore Binária de Busca (BST) de Pistas.
 * A inserção mantém a ordem alfabética. Evita duplicatas.
 * @param raizPistas Ponteiro para o ponteiro da raiz da BST (para modificá-la).
 * @param pista O texto da pista a ser inserida.
 */
void inserirPista(PistaNode** raizPistas, const char* pista) {
    // Caso base: a árvore (ou sub-árvore) está vazia
    if (*raizPistas == NULL) {
        *raizPistas = criarPistaNode(pista);
        return;
    }
    
    // Compara a nova pista com a pista do nó atual
    int cmp = strcmp(pista, (*raizPistas)->pista);
    
    if (cmp < 0) {
        // Nova pista vem antes alfabeticamente -> insere à esquerda
        inserirPista(&((*raizPistas)->esquerda), pista);
    } else if (cmp > 0) {
        // Nova pista vem depois alfabeticamente -> insere à direita
        inserirPista(&((*raizPistas)->direita), pista);
    }
    // Se cmp == 0, a pista já existe. Não fazemos nada (evita duplicatas).
}

/**
 * @brief Controla a navegação interativa pela mansão e coleta pistas.
 * O jogador pode escolher 'e', 'd' ou 's' (sair).
 * As pistas encontradas são adicionadas à BST.
 * @param salaAtual A sala de onde a exploração começa (raiz do mapa).
 * @param raizPistas Ponteiro para o ponteiro da raiz da BST de Pistas.
 */
void explorarSalasComPistas(Sala* salaAtual, PistaNode** raizPistas) {
    char escolha;
    Sala* salaAnterior = salaAtual; // Para o caso de tentar um caminho nulo

    while (1) { // Loop infinito, quebra com a opção 's'
        printf("\n----------------------------------------\n");
        printf("Você está em: %s\n", salaAtual->nome);

        // --- Lógica de Coleta de Pista ---
        // Verifica se a sala ATUAL tem uma pista (se a string não está vazia)
        if (strlen(salaAtual->pista) > 0) {
            printf("Você encontrou uma pista: %s\n", salaAtual->pista);
            
            // Adiciona a pista à BST
            inserirPista(raizPistas, salaAtual->pista);
            
            // Limpa a pista da sala para não ser coletada novamente
            strcpy(salaAtual->pista, "");
        } else {
            printf("Nenhuma pista nova aqui.\n");
        }

        // --- Lógica de Navegação ---
        printf("Escolha seu caminho:\n");
        if (salaAtual->esquerda != NULL) {
            printf(" (e) Esquerda: %s\n", salaAtual->esquerda->nome);
        }
        if (salaAtual->direita != NULL) {
            printf(" (d) Direita: %s\n", salaAtual->direita->nome);
        }
        printf(" (s) Sair da mansão\n");
        printf("Sua escolha: ");
        
        scanf(" %c", &escolha);
        
        salaAnterior = salaAtual; // Guarda a sala atual

        // Processa a escolha do jogador
        if (escolha == 'e' || escolha == 'E') {
            if (salaAtual->esquerda != NULL) {
                salaAtual = salaAtual->esquerda; // Move para a esquerda
            } else {
                printf("Caminho bloqueado. Você permanece em %s.\n", salaAtual->nome);
            }
        } else if (escolha == 'd' || escolha == 'D') {
            if (salaAtual->direita != NULL) {
                salaAtual = salaAtual->direita; // Move para a direita
            } else {
                printf("Caminho bloqueado. Você permanece em %s.\n", salaAtual->nome);
            }
        } else if (escolha == 's' || escolha == 'S') {
            printf("Você decide sair da mansão por enquanto...\n");
            break; // Sai do loop 'while'
        } else {
            printf("Opção inválida. Tente novamente.\n");
        }
    }
}

/**
 * @brief Exibe todas as pistas da BST em ordem alfabética.
 * Utiliza um percurso em-ordem (In-Order Traversal: Esquerda, Raiz, Direita).
 * @param raizPistas A raiz da BST de Pistas.
 */
void exibirPistas(PistaNode* raizPistas) {
    // Caso base da recursão
    if (raizPistas == NULL) {
        return;
    }
    
    // 1. Visita a sub-árvore esquerda (menores)
    exibirPistas(raizPistas->esquerda);
    
    // 2. Visita o nó raiz (imprime a pista)
    printf("- %s\n", raizPistas->pista);
    
    // 3. Visita a sub-árvore direita (maiores)
    exibirPistas(raizPistas->direita);
}

/**
 * @brief Libera toda a memória alocada para a árvore da Mansão.
 * @param sala O nó raiz do mapa.
 */
void liberarMemoriaSala(Sala* sala) {
    if (sala == NULL) {
        return;
    }
    liberarMemoriaSala(sala->esquerda);
    liberarMemoriaSala(sala->direita);
    free(sala);
}

/**
 * @brief Libera toda a memória alocada para a árvore de Pistas (BST).
 * @param no O nó raiz da BST de Pistas.
 */
void liberarMemoriaPista(PistaNode* no) {
    if (no == NULL) {
        return;
    }
    liberarMemoriaPista(no->esquerda);
    liberarMemoriaPista(no->direita);
    free(no);
}

/**
 * @brief Função principal (main)
 * Monta o mapa da mansão com as pistas e inicia a exploração.
 * Ao final, exibe as pistas coletadas.
 */
int main() {
    // 1. Inicializa as raízes das duas árvores
    Sala* hall = NULL;
    PistaNode* raizPistas = NULL;

    // 2. Montagem do Mapa da Mansão (com pistas)
    // Nível 0 (Raiz)
    hall = criarSala("Hall de Entrada", "Um convite amassado no chão");

    // Nível 1
    hall->esquerda = criarSala("Sala de Estar", "Retrato com olhos arranhados");
    hall->direita = criarSala("Sala de Jantar", NULL); // Sem pista

    // Nível 2
    hall->esquerda->esquerda = criarSala("Biblioteca", "Livro de venenos aberto");
    hall->esquerda->direita = criarSala("Jardim de Inverno", "Marca de bota na terra fofa");
    hall->direita->direita = criarSala("Cozinha", "Faca de chef faltando");
    
    // Nível 3 (Folhas)
    hall->esquerda->esquerda->esquerda = criarSala("Escritório Secreto", "Testamento rasgado");
    hall->direita->direita->esquerda = criarSala("Despensa", "Ratoeira desarmada com queijo");

    // 3. Início da Exploração
    printf("--- Bem-vindo ao Detective Quest: A Coleta de Pistas ---\n");
    printf("Explore a mansão. Pistas encontradas serão guardadas.\n");

    // Passamos o endereço da raiz da BST de pistas (&raizPistas)
    // para que a função possa modificá-la.
    explorarSalasComPistas(hall, &raizPistas);

    // 4. Exibição dos Resultados
    printf("\n\n--- RELATÓRIO FINAL: PISTAS COLETADAS ---\n");
    
    if (raizPistas == NULL) {
        printf("Você não coletou nenhuma pista.\n");
    } else {
        printf("Pistas em ordem alfabética:\n");
        exibirPistas(raizPistas);
    }

    // 5. Limpeza de Memória
    liberarMemoriaSala(hall);
    liberarMemoriaPista(raizPistas);
    
    printf("\nObrigado por jogar!\n");

    return 0;
}