#ifndef TURMA_H
#define TURMA_H

#include "dados.h"
#include "banco.h"
#include "lista.h"

// Retorna uma struct turma preenchida
Turma* criarTurma(int codigo, Disciplina *disciplina, Professor *professor);

// Converte o resultado da uma busca para uma lista de turmas
Lista* converterParaTurma(PGresult* result);

// Exclui todas as turma do banco de dados
void excluirTurmas();

// Busca as turmas no banco de dados
Lista* buscarTurmas();

// Insere uma turma no banco de dados
void inserirTurma(Turma* turma);

// Busca uma turma usando o código e retorna seu endereço
Turma* buscarTurma(Lista* turmas, int codigo_busca);

// Imprime todas as turmas
void imprimeTurmas(Lista* lst_turmas, Lista* lst_alunoTurma);

#endif