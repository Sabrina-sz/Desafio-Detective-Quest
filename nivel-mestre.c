#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Constantes e Estruturas ---

// Tamanho da Tabela Hash (pode ser qualquer primo, mas 10 é ok para este exemplo)
#define HASH_SIZE 10

/**
 * @brief Estrutura da Árvore da Mansão (Mapa)
 * Cada sala tem nome, uma pista opcional, e filhos.
 */
typedef struct Sala {
    char nome[100];
    char pista[100]; // Pista estática da sala
    struct Sala* esquerda;
    struct Sala* direita;
} Sala;

/**
 * @brief Estrutura da Árvore de Pistas (BST)
 * Armazena as pistas coletadas em ordem alfabética.
 */
typedef struct PistaNode {
    char pista[100];
    struct PistaNode* esquerda;
    struct PistaNode* direita;
} PistaNode;

/**
 * @brief Estrutura do Nó da Tabela Hash (para chaining)
 * Associa uma pista (chave) a um suspeito (valor).
 */
typedef struct HashNode {
    char pista[100];
    char suspeito[100];
    struct HashNode* next;
} HashNode;

/**
 * @brief Estrutura da Tabela Hash
 * Um array de ponteiros para os "buckets" (listas ligadas).
 */
typedef struct {
    HashNode* buckets[HASH_SIZE];
} HashTable;

// --- Protótipos das Funções ---

// Funções da Mansão (Árvore Binária)
Sala* criarSala(const char* nome, const char* pista);
void explorarSalas(Sala* salaAtual, PistaNode** raizPistas, HashTable* tabelaSuspeitos);
void liberarMemoriaSala(Sala* sala);

// Funções das Pistas (BST)
void inserirPista(PistaNode** raizPistas, const char* pista);
PistaNode* criarPistaNode(const char* pista);
void exibirPistas(PistaNode* raizPistas);
void liberarMemoriaPista(PistaNode* no);

// Funções da Tabela Hash
unsigned int hashFunction(const char* pista);
void inserirNaHash(HashTable* table, const char* pista, const char* suspeito);
const char* encontrarSuspeito(HashTable* table, const char* pista);
void inicializarHashTable(HashTable* table);
void liberarMemoriaHash(HashTable* table);

// Funções do Julgamento
int contarPistasParaSuspeito(PistaNode* raizPistas, HashTable* tabelaSuspeitos, const char* suspeitoAlvo);
void verificarSuspeitoFinal(PistaNode* raizPistas, HashTable* tabelaSuspeitos);


// --- Implementação das Funções ---

/**
 * @brief (Mansão) Cria dinamicamente um cômodo (Sala).
 * @param nome O nome do cômodo.
 * @param pista A pista associada (NULL ou "" se não houver).
 * @return Ponteiro para a Sala criada.
 */
Sala* criarSala(const char* nome, const char* pista) {
    Sala* novaSala = (Sala*)malloc(sizeof(Sala));
    if (!novaSala) {
        printf("Erro fatal de alocação (Sala)!\n");
        exit(1);
    }
    strcpy(novaSala->nome, nome);
    if (pista != NULL) {
        strcpy(novaSala->pista, pista);
    } else {
        strcpy(novaSala->pista, ""); // Sem pista
    }
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    return novaSala;
}

/**
 * @brief (BST) Cria um nó auxiliar para a BST de Pistas.
 */
PistaNode* criarPistaNode(const char* pista) {
    PistaNode* novoNode = (PistaNode*)malloc(sizeof(PistaNode));
    if (!novoNode) {
        printf("Erro fatal de alocação (PistaNode)!\n");
        exit(1);
    }
    strcpy(novoNode->pista, pista);
    novoNode->esquerda = NULL;
    novoNode->direita = NULL;
    return novoNode;
}

/**
 * @brief (BST) Insere uma nova pista na Árvore de Pistas (BST).
 * Mantém a ordem alfabética e evita duplicatas.
 * @param raizPistas Ponteiro para a raiz da BST de Pistas.
 * @param pista A pista a ser inserida.
 */
void inserirPista(PistaNode** raizPistas, const char* pista) {
    if (*raizPistas == NULL) {
        *raizPistas = criarPistaNode(pista);
        return;
    }
    int cmp = strcmp(pista, (*raizPistas)->pista);
    if (cmp < 0) {
        inserirPista(&((*raizPistas)->esquerda), pista);
    } else if (cmp > 0) {
        inserirPista(&((*raizPistas)->direita), pista);
    }
    // Se cmp == 0, a pista já existe, não faz nada.
}

/**
 * @brief (Hash) Função de hash simples para strings.
 */
unsigned int hashFunction(const char* pista) {
    unsigned long hash = 5381;
    int c;
    while ((c = *pista++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    return hash % HASH_SIZE;
}

/**
 * @brief (Hash) Inicializa a tabela hash (define buckets como NULL).
 */
void inicializarHashTable(HashTable* table) {
    for (int i = 0; i < HASH_SIZE; i++) {
        table->buckets[i] = NULL;
    }
}

/**
 * @brief (Hash) Insere associação pista/suspeito na tabela hash.
 * @param table Ponteiro para a Tabela Hash.
 * @param pista A chave (pista).
 * @param suspeito O valor (suspeito).
 */
void inserirNaHash(HashTable* table, const char* pista, const char* suspeito) {
    unsigned int index = hashFunction(pista);
    
    // Cria o novo nó
    HashNode* newNode = (HashNode*)malloc(sizeof(HashNode));
    if (!newNode) {
        printf("Erro fatal de alocação (HashNode)!\n");
        exit(1);
    }
    strcpy(newNode->pista, pista);
    strcpy(newNode->suspeito, suspeito);
    
    // Insere no início da lista (chaining)
    newNode->next = table->buckets[index];
    table->buckets[index] = newNode;
}

/**
 * @brief (Hash) Consulta o suspeito correspondente a uma pista.
 * @param table Ponteiro para a Tabela Hash.
 * @param pista A pista (chave) a ser procurada.
 * @return O nome do suspeito (string) ou NULL se não encontrado.
 */
const char* encontrarSuspeito(HashTable* table, const char* pista) {
    unsigned int index = hashFunction(pista);
    HashNode* current = table->buckets[index];
    
    // Varre a lista ligada (bucket)
    while (current != NULL) {
        if (strcmp(current->pista, pista) == 0) {
            return current->suspeito; // Encontrado
        }
        current = current->next;
    }
    return NULL; // Não encontrado
}

/**
 * @brief (Core) Navega pela árvore (mansão) e ativa o sistema de pistas.
 * @param salaAtual A sala inicial (raiz).
 * @param raizPistas Ponteiro para a raiz da BST de Pistas.
 * @param tabelaSuspeitos Ponteiro para a Tabela Hash.
 */
void explorarSalas(Sala* salaAtual, PistaNode** raizPistas, HashTable* tabelaSuspeitos) {
    char escolha;
    
    while (1) {
        printf("\n----------------------------------------\n");
        printf("Você está em: %s\n", salaAtual->nome);

        // --- Sistema de Pistas ---
        if (strlen(salaAtual->pista) > 0) {
            const char* pistaEncontrada = salaAtual->pista;
            const char* suspeito = encontrarSuspeito(tabelaSuspeitos, pistaEncontrada);
            
            printf("Você encontrou uma pista: '%s'\n", pistaEncontrada);
            if (suspeito != NULL) {
                printf("...Parece apontar para %s.\n", suspeito);
            } else {
                printf("...Uma pista estranha, não aponta para ninguém conhecido.\n");
            }
            
            // Adiciona na BST e "remove" da sala
            inserirPista(raizPistas, pistaEncontrada);
            strcpy(salaAtual->pista, ""); // Marca como coletada
        } else {
            printf("Nenhuma pista nova aqui.\n");
        }

        // --- Navegação ---
        printf("Escolha seu caminho:\n");
        if (salaAtual->esquerda != NULL) printf(" (e) Esquerda: %s\n", salaAtual->esquerda->nome);
        if (salaAtual->direita != NULL) printf(" (d) Direita: %s\n", salaAtual->direita->nome);
        printf(" (s) Sair para o Julgamento\n");
        printf("Sua escolha: ");
        
        scanf(" %c", &escolha);

        if (escolha == 'e' || escolha == 'E') {
            if (salaAtual->esquerda != NULL) {
                salaAtual = salaAtual->esquerda;
            } else {
                printf("Caminho bloqueado.\n");
            }
        } else if (escolha == 'd' || escolha == 'D') {
            if (salaAtual->direita != NULL) {
                salaAtual = salaAtual->direita;
            } else {
                printf("Caminho bloqueado.\n");
            }
        } else if (escolha == 's' || escolha == 'S') {
            printf("Você reúne suas anotações e decide que é hora de acusar...\n");
            break; // Sai do loop de exploração
        } else {
            printf("Opção inválida.\n");
        }
    }
}

/**
 * @brief (BST) Exibe as pistas em ordem alfabética (In-Order).
 */
void exibirPistas(PistaNode* raizPistas) {
    if (raizPistas == NULL) return;
    exibirPistas(raizPistas->esquerda);
    printf("- %s\n", raizPistas->pista);
    exibirPistas(raizPistas->direita);
}

/**
 * @brief (Julgamento) Conta recursivamente quantas pistas na BST apontam para o suspeito.
 * @param raizPistas Raiz da BST de pistas coletadas.
 * @param tabelaSuspeitos A Tabela Hash para consulta.
 * @param suspeitoAlvo O nome do suspeito acusado.
 * @return Número de pistas encontradas para o alvo.
 */
int contarPistasParaSuspeito(PistaNode* raizPistas, HashTable* tabelaSuspeitos, const char* suspeitoAlvo) {
    if (raizPistas == NULL) {
        return 0; // Caso base da recursão
    }
    
    int contagem = 0;
    
    // Verifica o nó atual
    const char* suspeitoDaPista = encontrarSuspeito(tabelaSuspeitos, raizPistas->pista);
    if (suspeitoDaPista != NULL && strcmp(suspeitoDaPista, suspeitoAlvo) == 0) {
        contagem = 1;
    }
    
    // Soma com os resultados dos filhos
    return contagem +
           contarPistasParaSuspeito(raizPistas->esquerda, tabelaSuspeitos, suspeitoAlvo) +
           contarPistasParaSuspeito(raizPistas->direita, tabelaSuspeitos, suspeitoAlvo);
}

/**
 * @brief (Julgamento) Conduz à fase de julgamento final.
 * Pede a acusação e verifica se há evidências (>= 2 pistas).
 * @param raizPistas Raiz da BST de pistas coletadas.
 * @param tabelaSuspeitos A Tabela Hash para consulta.
 */
void verificarSuspeitoFinal(PistaNode* raizPistas, HashTable* tabelaSuspeitos) {
    printf("\n\n--- O JULGAMENTO FINAL ---\n");
    
    if (raizPistas == NULL) {
        printf("Você não coletou nenhuma pista. O caso está perdido.\n");
        return;
    }

    printf("Pistas que você coletou (em ordem alfabética):\n");
    exibirPistas(raizPistas);
    printf("----------------------------------------\n");

    char acusacao[100];
    printf("Com base nas evidências, quem é o culpado?\n");
    printf("(Suspeitos: Mordomo, Cozinheira, Jardineiro)\n");
    printf("Sua acusação: ");
    
    // Lê a linha inteira (permite nomes compostos, embora não usados aqui)
    scanf(" %[^\n]", acusacao); 
    
    // Verifica as pistas contra o acusado
    int nPistas = contarPistasParaSuspeito(raizPistas, tabelaSuspeitos, acusacao);

    printf("\nAnalisando o caso contra %s...\n", acusacao);
    printf("Você tem %d pista(s) que aponta(m) diretamente para %s.\n", nPistas, acusacao);

    // --- O Desfecho ---
    if (nPistas >= 2) {
        printf("\n*** DESFECHO: CULPADO! ***\n");
        printf("As evidências são irrefutáveis! %s confessa o crime!\n", acusacao);
        printf("Você solucionou o caso. Parabéns, Detetive!\n");
    } else {
        printf("\n*** DESFECHO: INOCENTE! ***\n");
        printf("Sua acusação falha! As evidências não são suficientes.\n");
        printf("O verdadeiro culpado escapa nas sombras...\n");
    }
}

// --- Funções de Limpeza de Memória ---

void liberarMemoriaSala(Sala* sala) {
    if (sala == NULL) return;
    liberarMemoriaSala(sala->esquerda);
    liberarMemoriaSala(sala->direita);
    free(sala);
}

void liberarMemoriaPista(PistaNode* no) {
    if (no == NULL) return;
    liberarMemoriaPista(no->esquerda);
    liberarMemoriaPista(no->direita);
    free(no);
}

void liberarMemoriaHash(HashTable* table) {
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode* current = table->buckets[i];
        while (current != NULL) {
            HashNode* temp = current;
            current = current->next;
            free(temp);
        }
    }
}


/**
 * @brief Função Principal (main)
 * Configura o jogo, popula as estruturas de dados e inicia o loop.
 */
int main() {
    // 1. Inicializar Estruturas
    Sala* hall = NULL;
    PistaNode* raizPistas = NULL;
    HashTable tabelaSuspeitos;
    inicializarHashTable(&tabelaSuspeitos);
    
    // 2. Popular a Tabela Hash (Pista -> Suspeito)
    // (O "banco de dados" do detetive)
    inserirNaHash(&tabelaSuspeitos, "Faca de chef faltando", "Cozinheira");
    inserirNaHash(&tabelaSuspeitos, "Marca de bota na terra", "Jardineiro");
    inserirNaHash(&tabelaSuspeitos, "Convite amassado", "Mordomo");
    inserirNaHash(&tabelaSuspeitos, "Livro de venenos aberto", "Cozinheira");
    inserirNaHash(&tabelaSuspeitos, "Testamento rasgado", "Mordomo");
    inserirNaHash(&tabelaSuspeitos, "Anel perdido na grama", "Jardineiro");

    // 3. Montar o Mapa da Mansão (com pistas estáticas)
    hall = criarSala("Hall de Entrada", "Convite amassado");
    hall->esquerda = criarSala("Sala de Estar", NULL);
    hall->direita = criarSala("Sala de Jantar", NULL);
    
    hall->esquerda->esquerda = criarSala("Biblioteca", "Livro de venenos aberto");
    hall->esquerda->direita = criarSala("Jardim de Inverno", "Marca de bota na terra");
    
    hall->direita->direita = criarSala("Cozinha", "Faca de chef faltando");
    hall->direita->esquerda = criarSala("Jardim dos Fundos", "Anel perdido na grama");

    hall->esquerda->esquerda->esquerda = criarSala("Escritório Secreto", "Testamento rasgado");

    // 4. Iniciar o Jogo
    printf("--- Detective Quest: O Julgamento Final ---\n");
    printf("Explore a mansão, colete as pistas e acuse o culpado.\n");
    printf("Você precisa de pelo menos 2 pistas contra o suspeito para vencer.\n");

    explorarSalas(hall, &raizPistas, &tabelaSuspeitos);
    
    // 5. Fase de Julgamento
    verificarSuspeitoFinal(raizPistas, &tabelaSuspeitos);

    // 6. Limpeza de Memória
    liberarMemoriaSala(hall);
    liberarMemoriaPista(raizPistas);
    liberarMemoriaHash(&tabelaSuspeitos);

    printf("\n(Fim de jogo)\n");
    return 0;
}