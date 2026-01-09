#ifndef DADOS_H
#define DADOS_H

#include <stdbool.h>

#include "lista.h"

typedef struct{
    int matricula;
    char *nome;
    char *cpf;
}Aluno;

typedef struct{
    char *codigo;
    char *nome;
}Disciplina;

typedef struct{
    int siape;
    char *nome;
}Professor;

typedef struct{
    int codigo;
    Disciplina *disciplina;
    Professor *professor;
}Turma;

typedef struct{
    Aluno *aluno;
    Turma *turma;
}AlunoTurma;

#endif