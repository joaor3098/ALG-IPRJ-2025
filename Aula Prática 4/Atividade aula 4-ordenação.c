#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Definindo o tamanho máximo para o teste (1MB = 1024 * 1024 bytes)
#define TAMANHO_MAX_BYTES (1024 * 1024)

// -------------------------------------------------------------------------
// 1. FUNÇÃO DE COMPARAÇÃO PARA QSORT
// -------------------------------------------------------------------------

/**
 * Função de comparação para qsort.
 * Compara dois elementos de unsigned char.
 * Retorna < 0 se a < b, 0 se a == b, > 0 se a > b.
 *
 * @param a Ponteiro para o primeiro elemento (unsigned char *).
 * @param b Ponteiro para o segundo elemento (unsigned char *).
 * @return Resultado da comparação.
 */
int comparar_uchar(const void *a, const void *b) {
    // Conversão dos ponteiros genéricos para ponteiros de unsigned char
    unsigned char val_a = *(const unsigned char *)a;
    unsigned char val_b = *(const unsigned char *)b;

    // Retorna a diferença, que atende aos requisitos de qsort
    // Se val_a é menor, (val_a - val_b) é negativo.
    // Se val_a é maior, (val_a - val_b) é positivo.
    // Se forem iguais, é zero.
    return (int)val_a - (int)val_b;
}

// -------------------------------------------------------------------------
// 2. FUNÇÕES AUXILIARES
// -------------------------------------------------------------------------

/**
 * Imprime um vetor de unsigned char (apenas os 10 primeiros e os 10 últimos se for grande).
 * @param vetor O vetor a ser impresso.
 * @param tamanho O número de elementos no vetor.
 */
void imprimir_vetor(const unsigned char *vetor, size_t tamanho, const char *titulo) {
    printf("--- %s (Tamanho: %zu) ---\n", titulo, tamanho);
    if (tamanho == 0) {
        printf("[Vazio]\n");
        return;
    }
    
    // Define quantos elementos mostrar no máximo
    size_t limite_mostrar = (tamanho > 20) ? 10 : tamanho;
    size_t i;

    // Imprime os primeiros elementos
    printf("[");
    for (i = 0; i < limite_mostrar; i++) {
        printf("%d", vetor[i]);
        if (i < tamanho - 1) printf(", ");
    }

    // Se o vetor for grande, mostra reticências e os últimos elementos
    if (tamanho > 20) {
        printf("..., ");
        for (i = tamanho - 10; i < tamanho; i++) {
            printf("%d", vetor[i]);
            if (i < tamanho - 1) printf(", ");
        }
    }
    printf("]\n");
}

/**
 * Gera um vetor de unsigned char aleatório de um dado tamanho.
 * @param tamanho O número de elementos a gerar.
 * @return Ponteiro para o vetor alocado dinamicamente.
 */
unsigned char* gerar_vetor_aleatorio(size_t tamanho) {
    if (tamanho == 0) return NULL;
    
    unsigned char *vetor = (unsigned char *)malloc(tamanho);
    if (vetor == NULL) {
        perror("Falha na alocação de memória");
        exit(EXIT_FAILURE);
    }

    for (size_t i = 0; i < tamanho; i++) {
        // Gera um valor aleatório entre 0 e 255 (unsigned char)
        vetor[i] = (unsigned char)(rand() % 256);
    }
    return vetor;
}

// -------------------------------------------------------------------------
// 3. FUNÇÃO DE TESTE E BENCHMARK
// -------------------------------------------------------------------------

/**
 * Realiza a ordenação e o benchmark de tempo.
 * @param vetor O vetor a ser ordenado.
 * @param tamanho O número de elementos no vetor.
 * @param nome_teste Nome descritivo do teste.
 */
void rodar_teste_e_benchmark(unsigned char *vetor, size_t tamanho, const char *nome_teste) {
    if (tamanho == 0 || vetor == NULL) {
        printf("Teste '%s' pulado: Vetor vazio ou nulo.\n", nome_teste);
        return;
    }

    printf("\n>>> Iniciando Teste: %s\n", nome_teste);
    
    // Captura o tempo inicial
    clock_t inicio = clock();

    // Ordenação: A solução da AI (biblioteca C - QuickSort)
    qsort(vetor, tamanho, sizeof(unsigned char), comparar_uchar);

    // Captura o tempo final
    clock_t fim = clock();

    // Calcula o tempo em segundos
    double tempo_execucao = (double)(fim - inicio) / CLOCKS_PER_SEC;

    // Verificação de sucesso (opcional, para vetores pequenos)
    int ordenado = 1;
    for (size_t i = 0; i < tamanho - 1; i++) {
        if (vetor[i] > vetor[i+1]) {
            ordenado = 0;
            break;
        }
    }
    
    // Imprime resultados do benchmark
    printf("Status da Ordenação: %s\n", ordenado ? "SUCESSO" : "FALHA");
    printf("Tempo de Execução (Benchmark): %.6f segundos\n", tempo_execucao);
    
    if (tamanho <= 50) {
        imprimir_vetor(vetor, tamanho, "Resultado Ordenado (Primeiros/Últimos)");
    }
}

// -------------------------------------------------------------------------
// 4. FUNÇÃO PRINCIPAL
// -------------------------------------------------------------------------

int main() {
    // Inicializa o gerador de números aleatórios
    srand((unsigned int)time(NULL));

    // =====================================================================
    // TESTE DE CASO DE CANTO 1: VETOR VAZIO
    // =====================================================================
    unsigned char *vazio = NULL;
    rodar_teste_e_benchmark(vazio, 0, "Caso de Canto: Vetor Vazio");

    // =====================================================================
    // TESTE DE CASO DE CANTO 2: VETOR PEQUENO
    // =====================================================================
    unsigned char pequeno[] = {45, 12, 90, 1, 55, 12, 0};
    size_t tam_pequeno = sizeof(pequeno) / sizeof(unsigned char);
    
    unsigned char *copia_pequeno = (unsigned char*)malloc(tam_pequeno);
    memcpy(copia_pequeno, pequeno, tam_pequeno);
    
    imprimir_vetor(pequeno, tam_pequeno, "Pequeno Original");
    rodar_teste_e_benchmark(copia_pequeno, tam_pequeno, "Caso de Canto: Vetor Pequeno Desordenado");
    free(copia_pequeno);

    // =====================================================================
    // TESTE DE CASO DE CANTO 3: VETOR JÁ ORDENADO
    // =====================================================================
    unsigned char ordenado[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    size_t tam_ordenado = sizeof(ordenado) / sizeof(unsigned char);
    
    unsigned char *copia_ordenado = (unsigned char*)malloc(tam_ordenado);
    memcpy(copia_ordenado, ordenado, tam_ordenado);

    rodar_teste_e_benchmark(copia_ordenado, tam_ordenado, "Caso de Canto: Vetor Já Ordenado");
    free(copia_ordenado);

    // =====================================================================
    // TESTE DE CASO DE CANTO 4: VETOR EM ORDEM REVERSA
    // =====================================================================
    unsigned char reverso[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    size_t tam_reverso = sizeof(reverso) / sizeof(unsigned char);
    
    unsigned char *copia_reverso = (unsigned char*)malloc(tam_reverso);
    memcpy(copia_reverso, reverso, tam_reverso);

    rodar_teste_e_benchmark(copia_reverso, tam_reverso, "Caso de Canto: Vetor em Ordem Reversa");
    free(copia_reverso);


    // =====================================================================
    // BENCHMARK PRINCIPAL: VETOR GRANDE (1MB)
    // =====================================================================
    printf("\n========================================================\n");
    printf("BENCHMARK PRINCIPAL: Ordenando 1.048.576 (1MB) elementos.\n");
    printf("========================================================\n");

    unsigned char *vetor_grande = gerar_vetor_aleatorio(TAMANHO_MAX_BYTES);
    
    imprimir_vetor(vetor_grande, TAMANHO_MAX_BYTES, "Grande Aleatório Original (Apenas Início)");

    // Roda o benchmark para o vetor de 1MB
    rodar_teste_e_benchmark(vetor_grande, TAMANHO_MAX_BYTES, "Benchmark: 1MB de unsigned char");

    // Libera a memória alocada
    free(vetor_grande);
    printf("\nMemória do vetor grande liberada.\n");

    return 0;
}
