#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <libpq-fe.h>

#include "lista.h"
#include "dados.h"
#include "banco.h"

// Retorna uma struct alunoTurma preenchida
AlunoTurma* criarAlunoTurma(Aluno *aluno, Turma *turma);

// Converte o resultado da uma busca para uma lista de alunoTurmas
Lista* converterParaAlunoTurma(PGresult* result);

// Exclui todos os alunoTurma do banco de dados
void excluirAlunoTurma();

// Busca os alunoTurma no banco de dados
Lista* buscarAlunoTurma();

// // Insere um alunoTurma no banco de dados
void inserirAlunoTurma(AlunoTurma* alunoTurma);
