#ifndef BANCO_H
#define BANCO_H

#include <stdbool.h>
#include <libpq-fe.h>

#include "lista.h"

bool isConexaoOk(PGconn* conexao);
bool isConsultaOK(PGresult* result);
bool isComandoOK(PGresult* result);

PGconn* abrirConexao();
void fecharConexao(PGconn* conexao);
void liberar(PGresult* result);

void executar(const char* sql, const char* const *paramValues, int nrParametros);
Lista* buscar(const char* sql, const char* const *paramValues, int nrParametros, Lista* converter(PGresult* res));

#endif