#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// -------------------------------------------------------------------------
// ESTRUTURA E FUNÇÕES DA LISTA ENCADEADA
// -------------------------------------------------------------------------

// Estrutura do Nó da Lista (Melhor Prática: char *nome alocado dinamicamente)
typedef struct NoLista {
    char *nome;             
    struct NoLista *proximo;
} NoLista;

/**
 * Cria e aloca memória para um novo nó, incluindo a string.
 * @param string_data A string a ser copiada para o novo nó.
 * @return Ponteiro para o novo nó.
 */
NoLista* criar_no_lista(const char *string_data) {
    NoLista *novo_no = (NoLista*)malloc(sizeof(NoLista));
    if (novo_no == NULL) {
        perror("Erro ao alocar memória para o nó");
        exit(EXIT_FAILURE);
    }

    // Aloca memória para a string e copia (strdup é eficiente)
    novo_no->nome = strdup(string_data); 
    if (novo_no->nome == NULL) {
        perror("Erro ao alocar memória para a string");
        free(novo_no);
        exit(EXIT_FAILURE);
    }

    novo_no->proximo = NULL;
    return novo_no;
}

/**
 * Insere um nó no início da lista.
 * @param cabeca Ponteiro para a cabeça atual da lista.
 * @param string_data A string a ser inserida.
 * @return A nova cabeça da lista.
 */
NoLista* inserir_inicio_lista(NoLista *cabeca, const char *string_data) {
    NoLista *novo_no = criar_no_lista(string_data);
    novo_no->proximo = cabeca;
    return novo_no;
}

// -------------------------------------------------------------------------
// SOMAS DA LISTA ENCADEADA
// -------------------------------------------------------------------------

/**
 * Soma o tamanho (comprimento) de todas as strings na lista de forma NÃO-RECURSIVA (ITERATIVA).
 * @param cabeca A cabeça da lista.
 * @return A soma total do tamanho das strings (excluindo '\0').
 */
int soma_tamanhos_iterativa(const NoLista *cabeca) {
    int soma = 0;
    const NoLista *atual = cabeca;
    
    // Percorre a lista até o final (NULL)
    while (atual != NULL) {
        // strlen retorna o comprimento da string (sem o terminador nulo)
        soma += (int)strlen(atual->nome);
        atual = atual->proximo;
    }
    
    return soma;
}

/**
 * Função auxiliar recursiva para calcular a soma dos tamanhos.
 * @param no O nó atual na recursão.
 * @return A soma parcial ou total.
 */
int soma_tamanhos_recursiva_aux(const NoLista *no) {
    // Caso base: Se o nó for NULL, a soma é 0 (fim da lista)
    if (no == NULL) {
        return 0;
    }
    
    // Passo recursivo:
    // 1. Soma o tamanho da string do nó atual.
    // 2. Adiciona o resultado da chamada recursiva para o próximo nó.
    return (int)strlen(no->nome) + soma_tamanhos_recursiva_aux(no->proximo);
}

/**
 * Wrapper para a função de soma recursiva.
 * @param cabeca A cabeça da lista.
 * @return A soma total do tamanho das strings.
 */
int soma_tamanhos_recursiva(const NoLista *cabeca) {
    return soma_tamanhos_recursiva_aux(cabeca);
}

/**
 * Libera toda a memória alocada dinamicamente para a lista.
 * @param cabeca A cabeça da lista.
 */
void liberar_lista(NoLista *cabeca) {
    NoLista *atual = cabeca;
    NoLista *proximo;

    while (atual != NULL) {
        proximo = atual->proximo;
        free(atual->nome); 
        free(atual);      
        atual = proximo;
    }
}


// -------------------------------------------------------------------------
// ESTRUTURA E FUNÇÕES DA ÁRVORE TERNÁRIA (3 filhos)
// -------------------------------------------------------------------------

// Estrutura do Nó da Árvore Ternária (3 ponteiros filhos)
typedef struct NoTernario {
    int valor; // Apenas um valor inteiro para teste
    struct NoTernario *filho_esq;  // Primeiro filho (Esquerda)
    struct NoTernario *filho_meio; // Segundo filho (Meio)
    struct NoTernario *filho_dir;  // Terceiro filho (Direita)
} NoTernario;

/**
 * Cria e aloca um novo nó ternário com um dado valor.
 * @param valor O valor do nó.
 * @return Ponteiro para o novo nó.
 */
NoTernario* criar_no_ternario(int valor) {
    NoTernario *novo_no = (NoTernario*)malloc(sizeof(NoTernario));
    if (novo_no == NULL) {
        perror("Erro ao alocar memória para o nó ternário");
        exit(EXIT_FAILURE);
    }
    novo_no->valor = valor;
    novo_no->filho_esq = NULL;
    novo_no->filho_meio = NULL;
    novo_no->filho_dir = NULL;
    return novo_no;
}

/**
 * Função recursiva para contar o número total de nós na árvore (Soma).
 * Este é um exemplo de travessia (soma) recursiva em uma estrutura não linear.
 * @param no O nó atual na recursão.
 * @return O número total de nós.
 */
int soma_nos_ternario(const NoTernario *no) {
    // Caso base: Se o nó for NULL, não contribui para a soma (é 0)
    if (no == NULL) {
        return 0;
    }
    
    // Passo recursivo:
    // 1. Conta o nó atual (1).
    // 2. Soma a contagem (recursiva) do filho esquerdo.
    // 3. Soma a contagem (recursiva) do filho do meio.
    // 4. Soma a contagem (recursiva) do filho direito.
    return 1 + 
           soma_nos_ternario(no->filho_esq) + 
           soma_nos_ternario(no->filho_meio) + 
           soma_nos_ternario(no->filho_dir);
}

/**
 * Libera toda a memória alocada dinamicamente para a árvore ternária.
 * Usa uma travessia pós-ordem.
 * @param no O nó atual a ser liberado.
 */
void liberar_arvore_ternaria(NoTernario *no) {
    if (no == NULL) {
        return;
    }
    // Percorre recursivamente antes de liberar o nó pai
    liberar_arvore_ternaria(no->filho_esq);
    liberar_arvore_ternaria(no->filho_meio);
    liberar_arvore_ternaria(no->filho_dir);
    
    free(no);
}

// -------------------------------------------------------------------------
// FUNÇÃO PRINCIPAL (TESTES)
// -------------------------------------------------------------------------

int main() {
    printf("================================================\n");
    printf("1. TESTES DE LISTA ENCADEADA DE STRINGS\n");
    printf("================================================\n");

    NoLista *lista = NULL;

    // Inserção na lista
    lista = inserir_inicio_lista(lista, "Alo");       // Tamanho 3
    lista = inserir_inicio_lista(lista, "Mundo");     // Tamanho 5
    lista = inserir_inicio_lista(lista, "Programacao"); // Tamanho 11
    
    // Soma esperada: 3 + 5 + 11 = 19
    
    // Funções de utilidade da lista (do código anterior)
    NoLista *atual = lista;
    printf("Lista de strings: ");
    while (atual != NULL) {
        printf("'%s'(%zu) -> ", atual->nome, strlen(atual->nome));
        atual = atual->proximo;
    }
    printf("NULL\n\n");
    
    // Soma Não-Recursiva (Iterativa)
    int soma_iterativa = soma_tamanhos_iterativa(lista);
    printf("Soma (Iterativa): %d (Esperado: 19)\n", soma_iterativa);

    // Soma Recursiva
    int soma_recursiva = soma_tamanhos_recursiva(lista);
    printf("Soma (Recursiva): %d (Esperado: 19)\n", soma_recursiva);

    // Liberação da lista
    liberar_lista(lista);
    lista = NULL;

    printf("\n================================================\n");
    printf("2. TESTES DE ÁRVORE TERNÁRIA\n");
    printf("================================================\n");
    
    // Construção de uma Árvore Ternária de Teste
    // Raiz (1)
    NoTernario *raiz = criar_no_ternario(1); 
    
    // Nível 1
    raiz->filho_esq = criar_no_ternario(2); 
    raiz->filho_meio = criar_no_ternario(3);
    raiz->filho_dir = criar_no_ternario(4);
    
    // Nível 2 (Filhos do nó '3')
    raiz->filho_meio->filho_esq = criar_no_ternario(5); // Nó 5
    raiz->filho_meio->filho_dir = criar_no_ternario(6); // Nó 6

    // Nível 3 (Filho do nó '5')
    raiz->filho_meio->filho_esq->filho_meio = criar_no_ternario(7); // Nó 7

    // Número total de nós: 1 (raiz) + 3 (nível 1) + 2 (nível 2) + 1 (nível 3) = 7

    printf("Árvore Ternária Construída:\n");
    printf("  1(raiz)\n");
    printf("  |-- 2(esq)\n");
    printf("  |-- 3(meio)\n");
    printf("  |   |-- 5(esq)\n");
    printf("  |   |   |-- 7(meio)\n");
    printf("  |   |-- 6(dir)\n");
    printf("  |-- 4(dir)\n");
    
    // Soma Recursiva (Contagem de nós)
    int total_nos = soma_nos_ternario(raiz);
    printf("\nSoma/Contagem de Nós na Árvore: %d (Esperado: 7)\n", total_nos);

    // Liberação da árvore
    liberar_arvore_ternaria(raiz);
    raiz = NULL;
    
    printf("\nMemória de todas as estruturas liberada com sucesso.\n");

    return 0;
}
