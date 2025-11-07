#ifndef LISTA_H
#define LISTA_H

// Estrutura do Nó da Lista
typedef struct NoLista {
    char *nome;             // Ponteiro: a melhor prática para strings de tamanhos variáveis
    struct NoLista *proximo;
} NoLista;

// Função para criar um novo nó
NoLista* criar_no(const char *string_data);

// Função para inserir um nó no início da lista (Exemplo)
NoLista* inserir_inicio(NoLista *cabeca, const char *string_data);

// Função para imprimir a lista
void imprimir_lista(NoLista *cabeca);

// Função essencial para liberar toda a memória alocada
void liberar_lista(NoLista *cabeca);

#endif // LISTA_H
