#ifndef DISCIPLINA_H
#define DISCIPLINA_H

#include "dados.h"
#include "banco.h"
#include "lista.h"

// Retorna uma struct disciplina preenchida
Disciplina* criarDisciplina(const char *codigo, const char *nome);

// Converte o resultado da uma busca para uma lista de disciplinas
Lista* converterParaDisciplina(PGresult* result);

// Exclui todas as disciplinas do banco de dados
void excluirDisciplinas();

// Busca as disciplinas no banco de dados
Lista* buscarDisciplinas();

// Insere uma disciplina no banco de dados
void inserirDisciplina(Disciplina* disciplina);

// Busca uma disciplina usando seu código e retorna seu endereço
Disciplina* buscarDisciplina(Lista* disciplinas, const char* codigo_busca);

// Imprime todas as disciplinas
void imprimeDisciplinas(Lista* lst_disciplinas);

#endif