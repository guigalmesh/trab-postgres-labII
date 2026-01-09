#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <libpq-fe.h>

#include "lista.h"
#include "dados.h"
#include "helper.h"
#include "banco.h"

Disciplina* criarDisciplina(const char *codigo, const char *nome){
    Disciplina* disciplina = (Disciplina*)malloc(sizeof(Disciplina));
    if(disciplina == NULL) return NULL;

    disciplina->codigo = (char*)malloc(strlen(codigo) + 1);
    strcpy(disciplina->codigo, codigo);

    disciplina->nome = (char*)malloc(strlen(nome) + 1);
    strcpy(disciplina->nome, nome);

    return disciplina;
}

Lista* converterParaDisciplina(PGresult* result){
    Lista* lst_disciplinas = lst_cria();
    for(int i = 0; i < PQntuples(result); i++){
        const char* codigo = PQgetvalue(result, i, 0);
        const char* nome = PQgetvalue(result, i, 1);
        lst_disciplinas = lst_insere(lst_disciplinas, criarDisciplina(codigo, nome));
    }
    return lst_disciplinas;
}

void excluirDisciplinas(){
    executar("DELETE from disciplina", NULL, 0);
}

Lista* buscarDisciplinas(){
    return buscar("SELECT * FROM disciplina ORDER BY codigo", NULL, 0, &converterParaDisciplina);
}

void inserirDisciplina(Disciplina* disciplina){
    const char* params[2];
    params[0] = disciplina->codigo;
    params[1] = disciplina->nome;
    executar("INSERT INTO disciplina (codigo, nome) VALUES ($1, $2);", params, 2);
}

Disciplina* buscarDisciplina(Lista* disciplinas, const char* codigo_busca){
    Lista* p = disciplinas;
    while(p != NULL) {
        Disciplina *disciplina = (Disciplina*)p->dado;
        if (strcmp(disciplina->codigo, codigo_busca) == 0) {
            return disciplina;
        }
        p = p->prox;
    }
    return NULL;
}

void imprimeDisciplinas(Lista* lst_disciplinas){
    printf("---------------\n\n");
    while(lst_disciplinas != NULL){
        Disciplina* disciplina = (Disciplina*)lst_disciplinas->dado;
        printf("-> Código: %s\n", disciplina->codigo);
        printf("-> Nome: %s\n", disciplina->nome);
        printf("\n");
        lst_disciplinas = lst_disciplinas->prox;
    }
    printf("---------------\n");
}