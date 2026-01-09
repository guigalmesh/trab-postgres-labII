#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <libpq-fe.h>

#include "lista.h"

bool isConexaoOk(PGconn* conexao){
    return PQstatus(conexao) == CONNECTION_OK; 
}

bool isConsultaOK(PGresult* result){
    return PQresultStatus(result) == PGRES_TUPLES_OK; // comando retornando uma informação bem-sucedido
}

bool isComandoOK(PGresult* result){
    return PQresultStatus(result) == PGRES_COMMAND_OK; // comando que não retorna nenhuma informação bem-sucedido
}

PGconn* abrirConexao(){
    PGconn* conexao = PQconnectdb("host=localhost port=5432 dbname=bancodedados user=postgres password=postgres");
    if(!isConexaoOk(conexao)){
        printf("Não se conectou com o banco. \nErro %s\n", PQerrorMessage(conexao));
        exit(1);
    }
    return conexao;
}

void fecharConexao(PGconn* conexao){
    PQfinish(conexao);
}

void liberar(PGresult* result){
    PQclear(result);
}

// executa um comando SQL parametrizado
void executar(const char* sql, const char* const *paramValues, int nrParametros){
    PGconn* conexao = abrirConexao();
    PGresult *result = PQexecParams(
        conexao,
        sql,
        nrParametros,
        NULL,
        paramValues,
        NULL,
        NULL,
        0
    );
    if(!isComandoOK(result)){
        fprintf(stderr, "Erro no comando: %s\n", PQerrorMessage(conexao));
    }
    liberar(result);
    fecharConexao(conexao);
}

// efetua uma consulta SQL parametrizada
Lista* buscar(const char* sql, const char* const *paramValues, int nrParametros, Lista* converter(PGresult* res)){
    PGconn* conexao = abrirConexao();
    Lista* node = lst_cria();

    PGresult *result = PQexecParams(
        conexao,
        sql,
        nrParametros,
        NULL,
        paramValues,
        NULL,
        NULL,
        0
    );

    if(isConsultaOK(result))
        node = converter(result);
    else
        fprintf(stderr, "Erro na consulta: %s\n", PQerrorMessage(conexao));
    
    liberar(result);
    fecharConexao(conexao);
    return node;
}