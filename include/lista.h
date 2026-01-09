#ifndef LISTA_H
#define LISTA_H

typedef struct Lista{
    void* dado;
    struct Lista *prox;
}Lista;

Lista* lst_cria();
bool is_lst_vazia(Lista* lista);
Lista* lst_insere(Lista* lista, void* dado);
void lst_liberar(Lista* lista);

#endif