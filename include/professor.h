#ifndef PROFESSOR_H
#define PROFESSOR_H

#include "dados.h"
#include "banco.h"
#include "lista.h"

// Retorna uma struct professor preenchida
Professor* criarProfessor(int siape, const char* nome);

// Converte o resultado da uma busca para uma lista de professores
Lista* converterParaProfessores(PGresult* result);

// Exclui todos os professoress do banco de dados
void excluirProfessores();

// Busca os professoress no banco de dados, retorna uma Lista
Lista* buscarProfessores();

// Insere um professore no banco de dados
void inserirProfessor(Professor* Professor);

// Busca o professor usando o siape e retorna seu endereço
Professor* buscarProfessor(Lista* professores, int siape);

// Imprime todos os professores
void imprimeProfessores(Lista* lst_professores);

#endif