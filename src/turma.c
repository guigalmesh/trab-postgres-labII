#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <libpq-fe.h>

#include "lista.h"
#include "dados.h"
#include "helper.h"
#include "banco.h"
#include "professor.h"
#include "disciplina.h"

Turma* criarTurma(int codigo, Disciplina *disciplina, Professor *professor){
    Turma* turma = (Turma*)malloc(sizeof(Turma));
    if(turma == NULL) return NULL;

    turma->codigo = codigo;
    turma->disciplina = disciplina;
    turma->professor = professor;

    return turma;
}

Lista* converterParaTurma(PGresult* result){
    Lista* lst_turmas = lst_cria();

    Lista* lst_disciplinas = buscarDisciplinas();
    Lista* lst_professores = buscarProfessores();

    for(int i = 0; i < PQntuples(result); i++){
        int codigo = atoi(PQgetvalue(result, i, 0));

        const char* codigo_buscado = PQgetvalue(result, i, 1);
        Disciplina *disciplina = buscarDisciplina(lst_disciplinas, codigo_buscado);

        int siape_buscado = atoi(PQgetvalue(result, i, 2));
        Professor *professor = buscarProfessor(lst_professores, siape_buscado);

        lst_turmas = lst_insere(lst_turmas, criarTurma(codigo, disciplina, professor));
    }
    lst_liberar(lst_disciplinas);
    lst_liberar(lst_professores);
    return lst_turmas;
}

void excluirTurmas(){
    executar("DELETE from turma", NULL, 0);
}

Lista* buscarTurmas(){
    return buscar("SELECT * FROM turma ORDER BY codigo", NULL, 0, &converterParaTurma);
}

void inserirTurma(Turma* turma){
    char codigo_str[16];
    char siape_str[16];
    converter_int_to_str(turma->codigo, codigo_str);
    converter_int_to_str(turma->professor->siape, siape_str);
    const char* params[3];
    params[0] = codigo_str;
    params[1] = turma->disciplina->codigo;
    params[2] = siape_str;
    executar("INSERT INTO turma (codigo, disciplina, professor) VALUES ($1, $2, $3);", params, 3);
}

Turma* buscarTurma(Lista* turmas, int codigo_busca){
    Lista* p = turmas;
    while(p != NULL) {
        Turma* turma = (Turma*)p->dado;
        if (turma->codigo == codigo_busca) {
            return turma;
        }
        p = p->prox;
    }
    return NULL;
}

void imprimeTurmas(Lista* lst_turmas, Lista* lst_alunoTurma){
    printf("---------------\n\n");
    while(lst_turmas != NULL){
        Turma* turma = (Turma*)lst_turmas->dado;
        printf("-> Código: %d\n", turma->codigo);
        printf("-> Disciplina: %s\n", turma->disciplina->nome);
        printf("-> Professor: %s\n", turma->professor->nome);
        printf("== Alunos matriculados ==\n");
        Lista* p_alunoTurma = lst_alunoTurma;
        while(p_alunoTurma != NULL){
            AlunoTurma* alunoTurma = (AlunoTurma*)p_alunoTurma->dado;
            if(alunoTurma->turma->codigo == turma->codigo)
                printf("- %s\n", alunoTurma->aluno->nome);
            p_alunoTurma = p_alunoTurma->prox;
        }
        printf("\n");
        lst_turmas = lst_turmas->prox;
    }
    printf("---------------\n");
}