#include <stdio.h>
#include <stdlib.h>
#include <string.h> // Para strlen e strdup/strcpy
#include "LISTA.h"

// Cria e aloca memória para um novo nó, incluindo a string
NoLista* criar_no(const char *string_data) {
    // 1. Aloca memória para a estrutura do nó
    NoLista *novo_no = (NoLista*)malloc(sizeof(NoLista));
    if (novo_no == NULL) {
        perror("Erro ao alocar memória para o nó");
        exit(EXIT_FAILURE);
    }

    // 2. Aloca memória para a string e copia os dados
    // Usar strdup é a forma mais limpa se disponível (POSIX/C23)
    // Se não disponível, use malloc + strcpy
    novo_no->nome = strdup(string_data); 
    
    // Alternativa (mais portável):
    // novo_no->nome = (char*)malloc(strlen(string_data) + 1);
    // if (novo_no->nome != NULL) {
    //     strcpy(novo_no->nome, string_data);
    // } else {
    //     perror("Erro ao alocar memória para a string");
    //     free(novo_no);
    //     exit(EXIT_FAILURE);
    // }

    novo_no->proximo = NULL;
    return novo_no;
}

// Insere um nó no início da lista
NoLista* inserir_inicio(NoLista *cabeca, const char *string_data) {
    NoLista *novo_no = criar_no(string_data);
    novo_no->proximo = cabeca;
    return novo_no; // A nova cabeça da lista
}

// Imprime todos os elementos
void imprimir_lista(NoLista *cabeca) {
    NoLista *atual = cabeca;
    printf("Lista: ");
    while (atual != NULL) {
        printf("[%s] -> ", atual->nome);
        atual = atual->proximo;
    }
    printf("NULL\n");
}

// Libera TODA a memória alocada dinamicamente
void liberar_lista(NoLista *cabeca) {
    NoLista *atual = cabeca;
    NoLista *proximo;

    while (atual != NULL) {
        proximo = atual->proximo;
        
        // 1. Libera a memória alocada para a STRING
        free(atual->nome); 
        
        // 2. Libera a memória alocada para a ESTRUTURA (Nó)
        free(atual);
        
        atual = proximo;
    }
}
