#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <libpq-fe.h>
#include <string.h>

#include "lista.h"
#include "dados.h"
#include "helper.h"
#include "banco.h"

Professor* criarProfessor(int siape, const char* nome){
    Professor* professor = (Professor*)malloc(sizeof(Professor));
    if(professor == NULL) return NULL;

    professor->siape = siape;

    professor->nome = (char*)malloc(strlen(nome) + 1);
    strcpy(professor->nome, nome);

    return professor;
}

Lista* converterParaProfessores(PGresult* result){
    Lista* lst_professores = lst_cria();
    
    for(int i = 0; i < PQntuples(result); i++){
        int siape = atoi(PQgetvalue(result, i, 0));
        const char* nome = PQgetvalue(result, i, 1);
        lst_professores = lst_insere(lst_professores, criarProfessor(siape, nome));
    }
    return lst_professores;
}

void excluirProfessores(){
    executar("DELETE from professor", NULL, 0);
}

Lista* buscarProfessores(){
    return buscar("SELECT * FROM professor ORDER BY siape", NULL, 0, &converterParaProfessores);
}

void inserirProfessor(Professor* professor){
    char siape_str[16];
    converter_int_to_str(professor->siape, siape_str);
    const char* params[2];
    params[0] = siape_str;
    params[1] = professor->nome;
    executar("INSERT INTO professor (siape, nome) VALUES ($1, $2);", params, 2);
}

Professor* buscarProfessor(Lista* professores, int siape_busca){
    Lista* p = professores;
    while(p != NULL) {
        Professor* professor = (Professor*)p->dado;
        if (professor->siape == siape_busca) {
            return professor;
        }
        p = p->prox;
    }
    return NULL;
}

void imprimeProfessores(Lista* lst_professores){
    printf("---------------\n\n");
    while(lst_professores != NULL){
        Professor* professor = (Professor*)lst_professores->dado;
        printf("-> Siape: %d\n", professor->siape);
        printf("-> Nome: %s\n", professor->nome);
        printf("\n");
        lst_professores = lst_professores->prox;
    }
    printf("---------------\n");
}