#ifndef ALUNOS_H
#define ALUNOS_H

#include "dados.h"
#include "banco.h"
#include "lista.h"

// Retorna uma struct aluno preenchida
Aluno* criarAluno(int matricula, const char *nome, const char *cpf);

// Converte o resultado da uma busca para uma lista de alunos
Lista* converterParaAlunos(PGresult* result);

// Exclui todos os alunos do banco de dados
void excluirAlunos();

// Busca os alunos no banco de dados
Lista* buscarAlunos();

// Insere um aluno no banco de dados
void inserirAluno(Aluno* aluno);

// Busca aluno usando sua matricula e retorna seu endereço
Aluno* buscarAluno(Lista* alunos, int matricula_busca);

// Imprime todos os alunos
void imprimeAlunos(Lista* lst_alunos);

#endif