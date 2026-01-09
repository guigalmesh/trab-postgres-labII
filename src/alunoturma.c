#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <libpq-fe.h>

#include "lista.h"
#include "dados.h"
#include "helper.h"
#include "banco.h"
#include "turma.h"
#include "alunos.h"

AlunoTurma* criarAlunoTurma(Aluno *aluno, Turma *turma){
    AlunoTurma* alunoTurma = (AlunoTurma*)malloc(sizeof(AlunoTurma));
    if(alunoTurma == NULL) return NULL;

    alunoTurma->aluno = aluno;
    alunoTurma->turma = turma;

    return alunoTurma;
}

Lista* converterParaAlunoTurma(PGresult* result){
    Lista* lst_alunoTurma = lst_cria();

    Lista* lst_alunos = buscarAlunos();
    Lista* lst_turmas = buscarTurmas();

    for(int i = 0; i < PQntuples(result); i++){
        
        int matricula_busca = atoi(PQgetvalue(result, i, 0));
        Aluno* aluno = buscarAluno(lst_alunos, matricula_busca);

        int codigo_busca = atoi(PQgetvalue(result, i, 1));
        Turma* turma = buscarTurma(lst_turmas, codigo_busca);

        lst_alunoTurma = lst_insere(lst_alunoTurma, criarAlunoTurma(aluno, turma));
    }
    return lst_alunoTurma;
}

void excluirAlunoTurma(){
    executar("DELETE from alunoturma", NULL, 0);
}

Lista* buscarAlunoTurma(){
    return buscar("SELECT * FROM alunoturma", NULL, 0, &converterParaAlunoTurma);
}

void inserirAlunoTurma(AlunoTurma* alunoTurma){
    char matricula_str[16];
    char codigo_str[16];

    converter_int_to_str(alunoTurma->aluno->matricula, matricula_str);
    converter_int_to_str(alunoTurma->turma->codigo, codigo_str);

    const char* params[2];
    params[0] = matricula_str;
    params[1] = codigo_str;
    executar("INSERT INTO alunoturma (aluno, turma) VALUES ($1, $2);", params, 2);
}
