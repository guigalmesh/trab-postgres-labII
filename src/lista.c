#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "lista.h"
#include "dados.h"

Lista* lst_cria(){
    return NULL;
}

bool is_lst_vazia(Lista* lista){
    return (lista == NULL);
}

Lista* lst_insere(Lista* lista, void* dado){
    Lista* novo = (Lista*)malloc(sizeof(Lista));
    
    novo->dado = dado;
    novo->prox = NULL;

    if(is_lst_vazia(lista))
        return novo;
    
    Lista* p = lista;
    while(p->prox != NULL)
        p = p->prox;
    
    p->prox = novo;
    
    return lista;
}

void lst_liberar(Lista* lista){
    while(is_lst_vazia(lista)){
        Lista* temp = lista->prox;
        free(lista);
        lista = temp;
    }
}