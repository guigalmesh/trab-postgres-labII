#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <libpq-fe.h>
#include <string.h>

#include "lista.h"
#include "dados.h"
#include "helper.h"
#include "banco.h"

Aluno* criarAluno(int matricula, const char *nome, const char *cpf){
    Aluno* aluno = (Aluno*)malloc(sizeof(Aluno));
    if(aluno == NULL) return NULL;

    aluno->matricula = matricula;

    aluno->nome = (char*)malloc(strlen(nome) + 1);
    strcpy(aluno->nome, nome);

    aluno->cpf = (char*)malloc(strlen(cpf) + 1);
    strcpy(aluno->cpf, cpf);

    return aluno;
}

Lista* converterParaAlunos(PGresult* result){
    Lista* lst_alunos = lst_cria();
    for(int i = 0; i < PQntuples(result); i++){
        int matricula = atoi(PQgetvalue(result, i, 0));
        const char* nome = PQgetvalue(result, i, 1);
        const char* cpf = PQgetvalue(result, i, 2);
        lst_alunos = lst_insere(lst_alunos, criarAluno(matricula, nome, cpf));
    }
    return lst_alunos;
}

void excluirAlunos(){
    executar("DELETE from aluno", NULL, 0);
}

Lista* buscarAlunos(){
    return buscar("SELECT * FROM aluno ORDER BY matricula", NULL, 0, &converterParaAlunos);
}

void inserirAluno(Aluno* aluno){
    char matricula_str[16];
    converter_int_to_str(aluno->matricula, matricula_str);
    const char* params[3];
    params[0] = matricula_str;
    params[1] = aluno->nome;
    params[2] = aluno->cpf;
    executar("INSERT INTO aluno (matricula, nome, cpf) VALUES ($1, $2, $3);", params, 3);
}

Aluno* buscarAluno(Lista* alunos, int matricula_busca){
    Lista* p = alunos;
    while(p != NULL) {
        Aluno* aluno = (Aluno*)p->dado;
        if (aluno->matricula == matricula_busca) {
            return aluno;
        }
        p = p->prox;
    }
    return NULL;
}

void imprimeAlunos(Lista* lst_alunos){
    printf("---------------\n\n");
    while(lst_alunos != NULL){
        Aluno* aluno = (Aluno*)lst_alunos->dado;
        printf("-> Matricula: %d\n", aluno->matricula);
        printf("-> Nome: %s\n", aluno->nome);
        printf("-> CPF: %s\n", aluno->cpf);
        printf("\n");
        lst_alunos = lst_alunos->prox;
    }
    printf("---------------\n");
}